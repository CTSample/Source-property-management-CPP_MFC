// DbResult.cpp : implementation of CDbResult.
//
#include "stdafx.h"
#include "Recordsets/DbResult.h"
#include "Connection/DbConnection.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDbResult::CDbResult(CDbConnection* pConn)
{
    m_pConn = pConn;
    m_pRs = NULL;
}

CDbResult::~CDbResult()
{
    Close();
}

void CDbResult::Open(LPCTSTR pszSql)
{
    Close();
    m_strSql = pszSql;
    m_pRs = new CRecordset(m_pConn->GetDatabase());
    try
    {
        m_pRs->Open(CRecordset::forwardOnly, pszSql, CRecordset::readOnly);
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        long lNative = (long)e->m_nRetCode;
        e->Delete();
        delete m_pRs;
        m_pRs = NULL;
        throw new CDataException(MDMS_E_QUERY_FAILED, strMsg, pszSql, lNative);
    }
    LoadRow();
}

void CDbResult::LoadRow()
{
    int nCols;
    int i;

    m_values.RemoveAll();
    if (m_pRs == NULL || m_pRs->IsEOF())
        return;
    nCols = (int)m_pRs->GetODBCFieldCount();
    try
    {
        for (i = 0; i < nCols; i++)
        {
            CString strValue;
            m_pRs->GetFieldValue((short)i, strValue);
            m_values.Add(strValue);
        }
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        e->Delete();
        throw new CDataException(MDMS_E_QUERY_FAILED, strMsg, m_strSql, 0);
    }
}

void CDbResult::Close()
{
    m_values.RemoveAll();
    if (m_pRs != NULL)
    {
        if (m_pRs->IsOpen())
            m_pRs->Close();
        delete m_pRs;
        m_pRs = NULL;
    }
}

BOOL CDbResult::IsOpen() const
{
    return m_pRs != NULL && m_pRs->IsOpen();
}

BOOL CDbResult::IsEof() const
{
    return m_pRs == NULL || m_pRs->IsEOF();
}

void CDbResult::MoveNext()
{
    if (m_pRs == NULL)
        return;
    try
    {
        m_pRs->MoveNext();
    }
    catch (CDBException* e)
    {
        CString strMsg = e->m_strError;
        e->Delete();
        throw new CDataException(MDMS_E_QUERY_FAILED, strMsg, m_strSql, 0);
    }
    LoadRow();
}

int CDbResult::GetColumnCount() const
{
    if (m_pRs == NULL)
        return 0;
    return (int)m_pRs->GetODBCFieldCount();
}

BOOL CDbResult::IsNull(int nCol)
{
    if (nCol < 0 || nCol >= m_values.GetSize())
        return TRUE;
    return m_values.GetAt(nCol).IsEmpty();
}

CString CDbResult::GetString(int nCol)
{
    if (nCol < 0 || nCol >= m_values.GetSize())
        return CString();
    return m_values.GetAt(nCol);
}

long CDbResult::GetLong(int nCol)
{
    double d = GetDouble(nCol);

    return (long)(d < 0 ? d - 0.5 : d + 0.5);
}

double CDbResult::GetDouble(int nCol)
{
    CString str = CMdmsUtil::Trim(GetString(nCol));
    double d = 0.0;

    if (str.IsEmpty())
        return 0.0;
    if (!CMdmsUtil::ParseDouble(str, d))
        return 0.0;
    return d;
}

COleCurrency CDbResult::GetCurrency(int nCol)
{
    return CMdmsUtil::MoneyFromDouble(GetDouble(nCol));
}

COleDateTime CDbResult::GetDate(int nCol)
{
    COleDateTime dt;
    CString str = GetString(nCol);

    if (!CSqlDialect::ParseOdbcDate(str, dt))
        dt.SetStatus(COleDateTime::null);
    return dt;
}

BOOL CDbResult::GetBool(int nCol)
{
    CString str = CMdmsUtil::Upper(CMdmsUtil::Trim(GetString(nCol)));

    return str == _T("1") || str == _T("-1") || str == _T("TRUE") || str == _T("YES");
}
