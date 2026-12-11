// MdmsUtil.h : string, money, date, validation and file-system helpers shared by all tiers.
//
#if !defined(MDMS_MDMSUTIL_H__INCLUDED_)
#define MDMS_MDMSUTIL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// All members are static; the class is a namespace substitute that VC6 exports cleanly.
class MDMSCOMMON_API CMdmsUtil
{
public:
    // ---- strings -----------------------------------------------------------
    static CString Trim(LPCTSTR psz);
    static CString Upper(LPCTSTR psz);
    static BOOL    IsBlank(LPCTSTR psz);
    static int     Split(LPCTSTR psz, TCHAR chSep, CStringArray& out);
    static CString Join(const CStringArray& in, LPCTSTR pszSep);
    static BOOL    EqualsNoCase(LPCTSTR a, LPCTSTR b);
    static CString QuoteSql(LPCTSTR psz);               // 'O''Neil'
    static CString LikePattern(LPCTSTR pszPrefix);      // O'Neil -> 'O''Neil%'
    static BOOL    ParseInt(LPCTSTR psz, long& lValue);
    static BOOL    ParseDouble(LPCTSTR psz, double& dValue);
    static CString PadLeft(LPCTSTR psz, int nWidth, TCHAR chPad);
    static CString PadRight(LPCTSTR psz, int nWidth, TCHAR chPad);
    static CString Truncate(LPCTSTR psz, int nMaxLen);

    // ---- money (COleCurrency, 4 decimal places internally) -----------------
    static COleCurrency MoneyFromDouble(double d);
    static double       MoneyToDouble(const COleCurrency& c);
    static COleCurrency RoundMoney(const COleCurrency& c, int nDecimals);    // half away from zero
    static COleCurrency MultiplyMoney(const COleCurrency& c, double dFactor, int nDecimals);
    static CString      FormatMoney(const COleCurrency& c);                  // 1234.50
    static CString      FormatMoneyDisplay(const COleCurrency& c);           // 1,234.50
    static BOOL         ParseMoney(LPCTSTR psz, COleCurrency& c);
    static double       RoundQty(double dQty, int nDecimals);

    // ---- dates -------------------------------------------------------------
    static CString      FormatIsoDate(const COleDateTime& dt);               // 2001-09-14
    static CString      FormatIsoDateTime(const COleDateTime& dt);           // 2001-09-14 09:12:44
    static BOOL         ParseIsoDate(LPCTSTR psz, COleDateTime& dt);
    static COleDateTime AddDays(const COleDateTime& dt, int nDays);
    static COleDateTime EndOfMonth(int nYear, int nMonth);
    static long         DaysBetween(const COleDateTime& from, const COleDateTime& to);
    static COleDateTime Today();

    // ---- validation --------------------------------------------------------
    static BOOL    IsValidEmail(LPCTSTR psz);
    static TCHAR   Ean13CheckDigit(LPCTSTR pszBody12);                       // '?' when input invalid
    static BOOL    IsValidEan13(LPCTSTR psz13);
    static BOOL    IsValidSku(LPCTSTR psz);                                  // 3..16 of A-Z 0-9 '-'
    static BOOL    IsValidPostalCode(LPCTSTR psz);

    // ---- file system / environment ----------------------------------------
    static CString GetModuleDirectory();                                     // folder of the running .exe, trailing '\'
    static CString CombinePath(LPCTSTR pszDir, LPCTSTR pszName);
    static BOOL    FileExists(LPCTSTR pszPath);
    static BOOL    EnsureDirectory(LPCTSTR pszDir);                          // creates every missing level
    static CString GetWorkstationName();
    static CString GetWindowsUserName();
};

#endif // !defined(MDMS_MDMSUTIL_H__INCLUDED_)
