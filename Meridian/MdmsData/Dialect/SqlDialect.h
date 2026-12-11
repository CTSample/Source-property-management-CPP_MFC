// SqlDialect.h : the few places where Jet 4.0 SQL and SQL Server 2000 T-SQL differ.
//
// All DAOs build SQL through this class so one code base serves both database profiles.
//
#if !defined(MDMS_SQLDIALECT_H__INCLUDED_)
#define MDMS_SQLDIALECT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum EDbProfile
{
    MDMS_PROFILE_JET = 0,
    MDMS_PROFILE_SQLSERVER = 1
};

class MDMSDATA_API CSqlDialect
{
public:
    CSqlDialect(EDbProfile eProfile = MDMS_PROFILE_JET) : m_eProfile(eProfile) {}

    EDbProfile GetProfile() const { return m_eProfile; }
    void       SetProfile(EDbProfile e) { m_eProfile = e; }
    static EDbProfile ParseProfile(LPCTSTR pszName);      // "SQLSERVER" -> SQL Server, anything else -> Jet

    CString NowExpr() const;                              // Now() | GETDATE()
    CString DateLiteral(const COleDateTime& dt) const;    // #2001-09-14 00:00:00# | '2001-09-14 00:00:00'
    CString DateOnlyLiteral(const COleDateTime& dt) const;
    CString BoolLiteral(BOOL b) const;                    // True/False | 1/0
    CString NullOrString(LPCTSTR psz) const;              // NULL when blank, else quoted
    CString NullOrLong(long l) const;                     // NULL when 0, else number
    CString MoneyLiteral(const COleCurrency& c) const;    // 1234.5000
    CString NumberLiteral(double d, int nDecimals) const;
    CString Concat(LPCTSTR pszA, LPCTSTR pszB) const;     // a & b | a + b
    CString IfNull(LPCTSTR pszExpr, LPCTSTR pszDefault) const;
    CString TopClause(int nRows) const;                   // "TOP 50 " (same in both dialects)
    CString LikePrefix(LPCTSTR pszPrefix) const;          // 'abc%' with quotes doubled
    CString LikeContains(LPCTSTR pszText) const;          // '%abc%'
    CString LastIdentitySql() const;                      // SELECT @@IDENTITY (works in both)
    CString ParamWhereDateRange(LPCTSTR pszColumn, const COleDateTime& from, const COleDateTime& to) const;

    // Parses an ODBC timestamp text such as "2001-09-14 09:12:44" or "2001-09-14".
    static BOOL ParseOdbcDate(LPCTSTR psz, COleDateTime& dt);

private:
    EDbProfile m_eProfile;
};

#endif // !defined(MDMS_SQLDIALECT_H__INCLUDED_)
