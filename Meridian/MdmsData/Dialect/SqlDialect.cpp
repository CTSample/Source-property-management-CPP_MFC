// SqlDialect.cpp : implementation of CSqlDialect.
//
#include "stdafx.h"
#include "Dialect/SqlDialect.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

EDbProfile CSqlDialect::ParseProfile(LPCTSTR pszName)
{
    if (CMdmsUtil::EqualsNoCase(pszName, MDMS_DB_SQLSERVER))
        return MDMS_PROFILE_SQLSERVER;
    return MDMS_PROFILE_JET;
}

CString CSqlDialect::NowExpr() const
{
    return (m_eProfile == MDMS_PROFILE_JET) ? _T("Now()") : _T("GETDATE()");
}

CString CSqlDialect::DateLiteral(const COleDateTime& dt) const
{
    CString str = CMdmsUtil::FormatIsoDateTime(dt);

    if (m_eProfile == MDMS_PROFILE_JET)
        return _T("#") + str + _T("#");
    return _T("'") + str + _T("'");
}

CString CSqlDialect::DateOnlyLiteral(const COleDateTime& dt) const
{
    CString str = CMdmsUtil::FormatIsoDate(dt) + _T(" 00:00:00");

    if (m_eProfile == MDMS_PROFILE_JET)
        return _T("#") + str + _T("#");
    return _T("'") + str + _T("'");
}

CString CSqlDialect::BoolLiteral(BOOL b) const
{
    if (m_eProfile == MDMS_PROFILE_JET)
        return b ? _T("True") : _T("False");
    return b ? _T("1") : _T("0");
}

CString CSqlDialect::NullOrString(LPCTSTR psz) const
{
    if (CMdmsUtil::IsBlank(psz))
        return _T("NULL");
    return CMdmsUtil::QuoteSql(psz);
}

CString CSqlDialect::NullOrLong(long l) const
{
    CString str;

    if (l == 0)
        return _T("NULL");
    str.Format(_T("%ld"), l);
    return str;
}

CString CSqlDialect::MoneyLiteral(const COleCurrency& c) const
{
    CString str;

    str.Format(_T("%.4f"), CMdmsUtil::MoneyToDouble(c));
    return str;
}

CString CSqlDialect::NumberLiteral(double d, int nDecimals) const
{
    CString str;
    CString strFmt;

    strFmt.Format(_T("%%.%df"), nDecimals);
    str.Format(strFmt, d);
    return str;
}

CString CSqlDialect::Concat(LPCTSTR pszA, LPCTSTR pszB) const
{
    CString str;

    str.Format(_T("%s %s %s"), pszA, (m_eProfile == MDMS_PROFILE_JET) ? _T("&") : _T("+"), pszB);
    return str;
}

CString CSqlDialect::IfNull(LPCTSTR pszExpr, LPCTSTR pszDefault) const
{
    CString str;

    if (m_eProfile == MDMS_PROFILE_JET)
        str.Format(_T("IIf(IsNull(%s), %s, %s)"), pszExpr, pszDefault, pszExpr);
    else
        str.Format(_T("ISNULL(%s, %s)"), pszExpr, pszDefault);
    return str;
}

CString CSqlDialect::TopClause(int nRows) const
{
    CString str;

    str.Format(_T("TOP %d "), nRows);
    return str;
}

CString CSqlDialect::LikePrefix(LPCTSTR pszPrefix) const
{
    return CMdmsUtil::LikePattern(pszPrefix);
}

CString CSqlDialect::LikeContains(LPCTSTR pszText) const
{
    CString str = CMdmsUtil::QuoteSql(pszText);

    str = str.Left(str.GetLength() - 1);
    return _T("'%") + str.Mid(1) + _T("%'");
}

CString CSqlDialect::LastIdentitySql() const
{
    return _T("SELECT @@IDENTITY");
}

CString CSqlDialect::ParamWhereDateRange(LPCTSTR pszColumn, const COleDateTime& from, const COleDateTime& to) const
{
    CString str;
    COleDateTime toNext = CMdmsUtil::AddDays(to, 1);

    str.Format(_T("(%s >= %s AND %s < %s)"), pszColumn, (LPCTSTR)DateOnlyLiteral(from), pszColumn,
               (LPCTSTR)DateOnlyLiteral(toNext));
    return str;
}

BOOL CSqlDialect::ParseOdbcDate(LPCTSTR psz, COleDateTime& dt)
{
    int nYear = 0;
    int nMonth = 0;
    int nDay = 0;
    int nHour = 0;
    int nMin = 0;
    int nSec = 0;
    int nFound;

    if (psz == NULL || *psz == '\0')
        return FALSE;
    nFound = _stscanf(psz, _T("%d-%d-%d %d:%d:%d"), &nYear, &nMonth, &nDay, &nHour, &nMin, &nSec);
    if (nFound < 3)
        return FALSE;
    if (dt.SetDateTime(nYear, nMonth, nDay, nHour, nMin, nSec) != 0)
        return FALSE;
    return TRUE;
}
