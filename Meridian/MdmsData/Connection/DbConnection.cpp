// DbConnection.cpp : implementation of CDbConnection and CDbTransaction.
//
#include "stdafx.h"
#include "Connection/DbConnection.h"
#include "Recordsets/DbResult.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsConfig.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Infrastructure/Logger.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDbConnection::CDbConnection()
{
    m_nDepth = 0;
    m_bRealTransaction = FALSE;
    m_dwStatements = 0;
}

CDbConnection::~CDbConnection()
{
    Close();
}

CString CDbConnection::BuildJetConnectString(LPCTSTR pszFile)
{
    CString str;

    str.Format(_T("DRIVER={Microsoft Access Driver (*.mdb)};DBQ=%s;DefaultDir=;UID=admin;PWD=;"), pszFile);
    return str;
}

CString CDbConnection::BuildJetAceConnectString(LPCTSTR pszFile)
{
    CString str;

    str.Format(_T("DRIVER={Microsoft Access Driver (*.mdb, *.accdb)};DBQ=%s;"), pszFile);
    return str;
}

CString CDbConnection::BuildSqlServerConnectString(LPCTSTR pszServer, LPCTSTR pszDatabase, BOOL bIntegrated,
                                                   LPCTSTR pszUser, LPCTSTR pszPassword)
{
    CString str;

    str.Format(_T("DRIVER={SQL Server};SERVER=%s;DATABASE=%s;"), pszServer, pszDatabase);
    if (bIntegrated)
        str += _T("Trusted_Connection=Yes;");
    else
    {
        CString strCred;
        strCred.Format(_T("UID=%s;PWD=%s;"), pszUser, pszPassword);
        str += strCred;
    }
    return str;
}

void CDbConnection::Open()
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();
    EDbProfile eProfile = CSqlDialect::ParseProfile(pCfg->GetDbProfile());
    CString strConn;

    if (eProfile == MDMS_PROFILE_JET)
        strConn = BuildJetConnectString(pCfg->GetJetPath());
    else
        strConn = BuildSqlServerConnectString(pCfg->GetSqlServer(), pCfg->GetSqlDatabase(), pCfg->UseIntegratedSecurity(),
                                              pCfg->GetString(_T("Database"), _T("User"), _T("")),
                                              pCfg->GetString(_T("Database"), _T("Password"), _T("")));
    if (eProfile == MDMS_PROFILE_JET)
    {
        // The classic Jet ODBC driver ships with Windows; if it is missing try the Access Database Engine driver.
        try
        {
            OpenWith(eProfile, strConn);
            return;
        }
        catch (CDataException* e)
        {
            e->Delete();
            CLogger::Instance()->Write(MDMS_LOG_WARN, _T("Db"), _T("Jet ODBC driver failed, trying the ACE driver"));
        }
        OpenWith(eProfile, BuildJetAceConnectString(pCfg->GetJetPath()));
        return;
    }
    OpenWith(eProfile, strConn);
}

void CDbConnection::OpenWith(EDbProfile eProfile, LPCTSTR pszConnectString)
{
    Close();
    m_dialect.SetProfile(eProfile);
    try
    {
        if (eProfile == MDMS_PROFILE_SQLSERVER)
            m_db.SetQueryTimeout(CMdmsConfig::Instance()->GetCommandTimeout());
        if (!m_db.OpenEx(pszConnectString, CDatabase::noOdbcDialog))
            throw new CDataException(MDMS_E_CONNECT_FAILED, _T("Cannot open database"), NULL, 0);
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        long lNative = (long)e->m_nRetCode;
        e->Delete();
        CLogger::Instance()->Write(MDMS_LOG_ERROR, _T("Db"), _T("Connect failed: ") + strMsg);
        throw new CDataException(MDMS_E_CONNECT_FAILED, _T("Cannot connect to the database: ") + strMsg, NULL, lNative);
    }
    m_nDepth = 0;
}

void CDbConnection::Close()
{
    if (m_db.IsOpen())
    {
        if (m_nDepth > 0 && m_bRealTransaction)
        {
            try
            {
                m_db.Rollback();
            }
            catch (CDBException* e)
            {
                e->Delete();
            }
            m_nDepth = 0;
        }
        m_nDepth = 0;
        m_db.Close();
    }
}

BOOL CDbConnection::IsOpen() const
{
    return m_db.IsOpen();
}

long CDbConnection::Execute(LPCTSTR pszSql)
{
    DWORD dwStart = GetTickCount();

    m_strLastSql = pszSql;
    m_dwStatements++;
    try
    {
        m_db.ExecuteSQL(pszSql);
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        long lNative = (long)e->m_nRetCode;
        e->Delete();
        CLogger::Instance()->Write(MDMS_LOG_ERROR, _T("Db"), _T("SQL failed: ") + strMsg + _T(" | ") + CString(pszSql));
        throw new CDataException(MDMS_E_QUERY_FAILED, strMsg, pszSql, lNative);
    }
    if (GetTickCount() - dwStart > 1000)
        CLogger::Instance()->WriteF(MDMS_LOG_WARN, _T("Db"), _T("Slow statement (%lu ms)"), (unsigned long)(GetTickCount() - dwStart));
    return 0;
}

long CDbConnection::InsertGetId(LPCTSTR pszInsertSql)
{
    Execute(pszInsertSql);
    return QueryLong(m_dialect.LastIdentitySql(), 0);
}

long CDbConnection::QueryLong(LPCTSTR pszSql, long lDefault)
{
    CDbResult rs(this);

    rs.Open(pszSql);
    if (rs.IsEof() || rs.IsNull(0))
        return lDefault;
    return rs.GetLong(0);
}

double CDbConnection::QueryDouble(LPCTSTR pszSql, double dDefault)
{
    CDbResult rs(this);

    rs.Open(pszSql);
    if (rs.IsEof() || rs.IsNull(0))
        return dDefault;
    return rs.GetDouble(0);
}

CString CDbConnection::QueryString(LPCTSTR pszSql, LPCTSTR pszDefault)
{
    CDbResult rs(this);

    rs.Open(pszSql);
    if (rs.IsEof() || rs.IsNull(0))
        return CString(pszDefault != NULL ? pszDefault : _T(""));
    return rs.GetString(0);
}

BOOL CDbConnection::Exists(LPCTSTR pszSql)
{
    CDbResult rs(this);

    rs.Open(pszSql);
    return !rs.IsEof();
}

void CDbConnection::BeginTransaction()
{
    try
    {
        if (m_nDepth == 0)
        {
            m_bRealTransaction = m_db.CanTransact();
            if (m_bRealTransaction && !m_db.BeginTrans())
                throw new CDataException(MDMS_E_TRANSACTION, _T("BeginTrans failed"), NULL, 0);
        }
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        e->Delete();
        throw new CDataException(MDMS_E_TRANSACTION, _T("BeginTrans failed: ") + strMsg, NULL, 0);
    }
    m_nDepth++;
}

void CDbConnection::CommitTransaction()
{
    if (m_nDepth <= 0)
        return;
    m_nDepth--;
    if (m_nDepth == 0 && m_bRealTransaction)
    {
        try
        {
            if (!m_db.CommitTrans())
                throw new CDataException(MDMS_E_TRANSACTION, _T("CommitTrans failed"), NULL, 0);
        }
        catch (CDBException* e)
        {
            CString strMsg = e->m_strError;
            e->Delete();
            throw new CDataException(MDMS_E_TRANSACTION, _T("CommitTrans failed: ") + strMsg, NULL, 0);
        }
    }
}

void CDbConnection::RollbackTransaction()
{
    if (m_nDepth <= 0)
        return;
    m_nDepth = 0;
    if (!m_bRealTransaction)
        return;
    try
    {
        m_db.Rollback();
    }
    catch (CDBException* e)
    {
        e->Delete();
    }
}

/////////////////////////////////////////////////////////////////////////////
// CDbTransaction

CDbTransaction::CDbTransaction(CDbConnection* pConn)
{
    m_pConn = pConn;
    m_bCommitted = FALSE;
    m_bOutermost = (pConn->GetTransactionDepth() == 0);
    m_pConn->BeginTransaction();
}

CDbTransaction::~CDbTransaction()
{
    if (!m_bCommitted && m_pConn->GetTransactionDepth() > 0)
        m_pConn->RollbackTransaction();
}

void CDbTransaction::Commit()
{
    m_bCommitted = TRUE;
    m_pConn->CommitTransaction();
}
