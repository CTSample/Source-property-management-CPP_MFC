// ReferenceDao.cpp : implementation of CParameterDao, CNumberingDao and CAuditDao.
//
#include "stdafx.h"
#include "Dao/ReferenceDao.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CParameterDao

CString CParameterDao::GetString(LPCTSTR pszKey, LPCTSTR pszDefault)
{
    CString strSql;

    strSql.Format(_T("SELECT ParamValue FROM SYSTEM_PARAMETER WHERE ParamKey = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszKey));
    return m_pConn->QueryString(strSql, pszDefault);
}

long CParameterDao::GetInt(LPCTSTR pszKey, long lDefault)
{
    CString str = GetString(pszKey, _T(""));
    long lValue;

    if (CMdmsUtil::ParseInt(str, lValue))
        return lValue;
    return lDefault;
}

BOOL CParameterDao::GetBool(LPCTSTR pszKey, BOOL bDefault)
{
    CString str = CMdmsUtil::Upper(GetString(pszKey, _T("")));

    if (str == _T("TRUE") || str == _T("1") || str == _T("YES"))
        return TRUE;
    if (str == _T("FALSE") || str == _T("0") || str == _T("NO"))
        return FALSE;
    return bDefault;
}

double CParameterDao::GetDouble(LPCTSTR pszKey, double dDefault)
{
    CString str = GetString(pszKey, _T(""));
    double d;

    if (CMdmsUtil::ParseDouble(str, d))
        return d;
    return dDefault;
}

BOOL CParameterDao::Exists(LPCTSTR pszKey)
{
    CString strSql;

    strSql.Format(_T("SELECT ParamId FROM SYSTEM_PARAMETER WHERE ParamKey = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszKey));
    return m_pConn->Exists(strSql);
}

void CParameterDao::SetValue(LPCTSTR pszKey, LPCTSTR pszValue)
{
    CString strSql;

    if (!Exists(pszKey))
        throw new CDataException(MDMS_E_NOT_FOUND, _T("Unknown system parameter"), pszKey, 0);
    strSql.Format(_T("UPDATE SYSTEM_PARAMETER SET ParamValue = %s WHERE ParamKey = %s"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszValue, 120)), (LPCTSTR)CMdmsUtil::QuoteSql(pszKey));
    m_pConn->Execute(strSql);
}

int CParameterDao::ListByCategory(LPCTSTR pszCategory, CStringArray& keysAndValues)
{
    CDbResult rs(m_pConn);
    CString strSql;

    keysAndValues.RemoveAll();
    strSql.Format(_T("SELECT ParamKey, ParamValue FROM SYSTEM_PARAMETER WHERE Category = %s ORDER BY ParamKey"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(pszCategory));
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        keysAndValues.Add(rs.GetString(0) + _T("=") + rs.GetString(1));
        rs.MoveNext();
    }
    return keysAndValues.GetSize();
}

/////////////////////////////////////////////////////////////////////////////
// CNumberingDao

CString CNumberingDao::Format(LPCTSTR pszPrefix, long lValue, int nPadding)
{
    CString strNum;

    strNum.Format(_T("%ld"), lValue);
    return CString(pszPrefix != NULL ? pszPrefix : _T("")) + CMdmsUtil::PadLeft(strNum, nPadding, '0');
}

long CNumberingDao::PeekNextValue(LPCTSTR pszSeqKey)
{
    CString strSql;

    strSql.Format(_T("SELECT NextValue FROM NUMBER_SEQUENCE WHERE SeqKey = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszSeqKey));
    return m_pConn->QueryLong(strSql, 0);
}

CString CNumberingDao::Next(LPCTSTR pszSeqKey)
{
    CDbTransaction tx(m_pConn);
    int nTry;

    for (nTry = 0; nTry < 5; nTry++)
    {
        CDbResult rs(m_pConn);
        CString strSql;
        CString strPrefix;
        long lNext;
        int nPad;

        strSql.Format(_T("SELECT Prefix, NextValue, Padding FROM NUMBER_SEQUENCE WHERE SeqKey = %s"),
                      (LPCTSTR)CMdmsUtil::QuoteSql(pszSeqKey));
        rs.Open(strSql);
        if (rs.IsEof())
            throw new CDataException(MDMS_E_NOT_FOUND, _T("Unknown number sequence"), pszSeqKey, 0);
        strPrefix = rs.GetString(0);
        lNext = rs.GetLong(1);
        nPad = (int)rs.GetLong(2);
        rs.Close();

        strSql.Format(_T("UPDATE NUMBER_SEQUENCE SET NextValue = %ld WHERE SeqKey = %s AND NextValue = %ld"),
                      lNext + 1, (LPCTSTR)CMdmsUtil::QuoteSql(pszSeqKey), lNext);
        m_pConn->Execute(strSql);
        strSql.Format(_T("SELECT NextValue FROM NUMBER_SEQUENCE WHERE SeqKey = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszSeqKey));
        if (m_pConn->QueryLong(strSql, 0) == lNext + 1)
        {
            tx.Commit();
            return Format(strPrefix, lNext, nPad);
        }
    }
    throw new CDataException(MDMS_E_CONCURRENCY, _T("Could not allocate a document number"), pszSeqKey, 0);
}

/////////////////////////////////////////////////////////////////////////////
// CAuditDao

void CAuditDao::Write(const SAuditRecord& rec)
{
    CString strSql;
    CString strOutcome = rec.strOutcome.IsEmpty() ? CString(_T("SUCCESS")) : rec.strOutcome;

    strSql.Format(_T("INSERT INTO AUDIT_LOG (EventAt, UserName, Workstation, EventType, EntityType, EntityKey, Description, ")
                  _T("BeforeText, AfterText, Outcome, CorrelationId) VALUES (%s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s)"),
                  (LPCTSTR)D().NowExpr(),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strUser, 20)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strWorkstation, 20)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strEventType, 24)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strEntityType, 24)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strEntityKey, 24)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(rec.strDescription, 120)),
                  (LPCTSTR)D().NullOrString(CMdmsUtil::Truncate(rec.strBefore, 120)),
                  (LPCTSTR)D().NullOrString(CMdmsUtil::Truncate(rec.strAfter, 120)),
                  (LPCTSTR)CMdmsUtil::QuoteSql(strOutcome),
                  (LPCTSTR)D().NullOrString(CMdmsUtil::Truncate(rec.strCorrelationId, 24)));
    m_pConn->Execute(strSql);
}

int CAuditDao::CountForEntity(LPCTSTR pszEntityType, LPCTSTR pszEntityKey)
{
    CString strSql;

    strSql.Format(_T("SELECT COUNT(*) FROM AUDIT_LOG WHERE EntityType = %s AND EntityKey = %s"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(pszEntityType), (LPCTSTR)CMdmsUtil::QuoteSql(pszEntityKey));
    return (int)m_pConn->QueryLong(strSql, 0);
}

int CAuditDao::CountByEvent(LPCTSTR pszEventType, const COleDateTime& from, const COleDateTime& to)
{
    CString strSql;

    strSql.Format(_T("SELECT COUNT(*) FROM AUDIT_LOG WHERE EventType = %s AND %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszEventType),
                  (LPCTSTR)D().ParamWhereDateRange(_T("EventAt"), from, to));
    return (int)m_pConn->QueryLong(strSql, 0);
}
