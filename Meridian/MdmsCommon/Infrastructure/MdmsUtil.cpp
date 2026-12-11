// MdmsUtil.cpp : implementation of CMdmsUtil.
//
#include "stdafx.h"
#include "Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// strings

CString CMdmsUtil::Trim(LPCTSTR psz)
{
    CString str(psz != NULL ? psz : _T(""));
    str.TrimLeft();
    str.TrimRight();
    return str;
}

CString CMdmsUtil::Upper(LPCTSTR psz)
{
    CString str(psz != NULL ? psz : _T(""));
    str.MakeUpper();
    return str;
}

BOOL CMdmsUtil::IsBlank(LPCTSTR psz)
{
    if (psz == NULL)
        return TRUE;
    while (*psz != '\0')
    {
        if (*psz != ' ' && *psz != '\t' && *psz != '\r' && *psz != '\n')
            return FALSE;
        psz++;
    }
    return TRUE;
}

int CMdmsUtil::Split(LPCTSTR psz, TCHAR chSep, CStringArray& out)
{
    CString strItem;

    out.RemoveAll();
    if (psz == NULL)
        return 0;
    while (*psz != '\0')
    {
        if (*psz == chSep)
        {
            out.Add(strItem);
            strItem.Empty();
        }
        else
            strItem += *psz;
        psz++;
    }
    out.Add(strItem);
    return out.GetSize();
}

CString CMdmsUtil::Join(const CStringArray& in, LPCTSTR pszSep)
{
    CString str;
    int i;

    for (i = 0; i < in.GetSize(); i++)
    {
        if (i > 0 && pszSep != NULL)
            str += pszSep;
        str += in.GetAt(i);
    }
    return str;
}

BOOL CMdmsUtil::EqualsNoCase(LPCTSTR a, LPCTSTR b)
{
    if (a == NULL)
        a = _T("");
    if (b == NULL)
        b = _T("");
    return lstrcmpi(a, b) == 0;
}

CString CMdmsUtil::QuoteSql(LPCTSTR psz)
{
    CString strOut = _T("'");

    if (psz != NULL)
    {
        while (*psz != '\0')
        {
            if (*psz == '\'')
                strOut += _T("''");
            else
                strOut += *psz;
            psz++;
        }
    }
    strOut += _T("'");
    return strOut;
}

CString CMdmsUtil::LikePattern(LPCTSTR pszPrefix)
{
    CString str = QuoteSql(pszPrefix);
    str = str.Left(str.GetLength() - 1);
    str += _T("%'");
    return str;
}

BOOL CMdmsUtil::ParseInt(LPCTSTR psz, long& lValue)
{
    CString str = Trim(psz);
    int nStart = 0;
    int i;

    if (str.IsEmpty())
        return FALSE;
    if (str[0] == '-' || str[0] == '+')
        nStart = 1;
    if (nStart >= str.GetLength())
        return FALSE;
    for (i = nStart; i < str.GetLength(); i++)
    {
        if (str[i] < '0' || str[i] > '9')
            return FALSE;
    }
    lValue = atol(str);
    return TRUE;
}

BOOL CMdmsUtil::ParseDouble(LPCTSTR psz, double& dValue)
{
    CString str = Trim(psz);
    int nDots = 0;
    int nDigits = 0;
    int i;

    if (str.IsEmpty())
        return FALSE;
    for (i = 0; i < str.GetLength(); i++)
    {
        TCHAR ch = str[i];
        if (ch >= '0' && ch <= '9')
            nDigits++;
        else if (ch == '.')
            nDots++;
        else if ((ch == '-' || ch == '+') && i == 0)
            continue;
        else
            return FALSE;
    }
    if (nDigits == 0 || nDots > 1)
        return FALSE;
    dValue = atof(str);
    return TRUE;
}

CString CMdmsUtil::PadLeft(LPCTSTR psz, int nWidth, TCHAR chPad)
{
    CString str(psz != NULL ? psz : _T(""));
    while (str.GetLength() < nWidth)
        str = CString(chPad) + str;
    return str;
}

CString CMdmsUtil::PadRight(LPCTSTR psz, int nWidth, TCHAR chPad)
{
    CString str(psz != NULL ? psz : _T(""));
    while (str.GetLength() < nWidth)
        str += chPad;
    return str;
}

CString CMdmsUtil::Truncate(LPCTSTR psz, int nMaxLen)
{
    CString str(psz != NULL ? psz : _T(""));
    if (nMaxLen >= 0 && str.GetLength() > nMaxLen)
        str = str.Left(nMaxLen);
    return str;
}

/////////////////////////////////////////////////////////////////////////////
// money

COleCurrency CMdmsUtil::MoneyFromDouble(double d)
{
    COleCurrency cur;
    CY cy;

    if (SUCCEEDED(VarCyFromR8(d, &cy)))
    {
        cur.m_cur = cy;
        cur.m_status = COleCurrency::valid;
    }
    return cur;
}

double CMdmsUtil::MoneyToDouble(const COleCurrency& c)
{
    double d = 0.0;

    if (c.GetStatus() == COleCurrency::valid)
        VarR8FromCy(c.m_cur, &d);
    return d;
}

COleCurrency CMdmsUtil::RoundMoney(const COleCurrency& c, int nDecimals)
{
    COleCurrency result = c;
    LONGLONG llStep = 1;
    LONGLONG llValue;
    BOOL bNegative;
    int i;

    if (c.GetStatus() != COleCurrency::valid)
        return c;
    if (nDecimals < 0)
        nDecimals = 0;
    if (nDecimals > 4)
        nDecimals = 4;
    for (i = nDecimals; i < 4; i++)
        llStep = llStep * 10;

    llValue = c.m_cur.int64;
    bNegative = (llValue < 0);
    if (bNegative)
        llValue = -llValue;
    llValue = ((llValue + llStep / 2) / llStep) * llStep;
    if (bNegative)
        llValue = -llValue;
    result.m_cur.int64 = llValue;
    return result;
}

COleCurrency CMdmsUtil::MultiplyMoney(const COleCurrency& c, double dFactor, int nDecimals)
{
    return RoundMoney(MoneyFromDouble(MoneyToDouble(c) * dFactor), nDecimals);
}

CString CMdmsUtil::FormatMoney(const COleCurrency& c)
{
    CString str;
    double d = MoneyToDouble(RoundMoney(c, 2));

    str.Format(_T("%.2f"), d);
    return str;
}

CString CMdmsUtil::FormatMoneyDisplay(const COleCurrency& c)
{
    CString strPlain = FormatMoney(c);
    CString strSign;
    CString strInt;
    CString strFrac;
    CString strOut;
    int nDot = strPlain.Find('.');
    int nCount = 0;
    int i;

    if (strPlain.GetLength() > 0 && strPlain[0] == '-')
    {
        strSign = _T("-");
        strPlain = strPlain.Mid(1);
        nDot--;
    }
    if (nDot < 0)
    {
        strInt = strPlain;
    }
    else
    {
        strInt = strPlain.Left(nDot);
        strFrac = strPlain.Mid(nDot);
    }
    for (i = strInt.GetLength() - 1; i >= 0; i--)
    {
        if (nCount > 0 && (nCount % 3) == 0)
            strOut = CString(",") + strOut;
        strOut = CString(strInt[i]) + strOut;
        nCount++;
    }
    return strSign + strOut + strFrac;
}

BOOL CMdmsUtil::ParseMoney(LPCTSTR psz, COleCurrency& c)
{
    CString strClean;
    double d;
    int i;
    CString str = Trim(psz);

    for (i = 0; i < str.GetLength(); i++)
    {
        TCHAR ch = str[i];
        if (ch == '$' || ch == ',' || ch == ' ')
            continue;
        strClean += ch;
    }
    if (!ParseDouble(strClean, d))
        return FALSE;
    c = MoneyFromDouble(d);
    return c.GetStatus() == COleCurrency::valid;
}

double CMdmsUtil::RoundQty(double dQty, int nDecimals)
{
    double dScale = 1.0;
    int i;

    for (i = 0; i < nDecimals; i++)
        dScale *= 10.0;
    if (dQty < 0)
        return -(double)((__int64)(-dQty * dScale + 0.5)) / dScale;
    return (double)((__int64)(dQty * dScale + 0.5)) / dScale;
}

/////////////////////////////////////////////////////////////////////////////
// dates

CString CMdmsUtil::FormatIsoDate(const COleDateTime& dt)
{
    if (dt.GetStatus() != COleDateTime::valid)
        return _T("");
    return dt.Format(_T("%Y-%m-%d"));
}

CString CMdmsUtil::FormatIsoDateTime(const COleDateTime& dt)
{
    if (dt.GetStatus() != COleDateTime::valid)
        return _T("");
    return dt.Format(_T("%Y-%m-%d %H:%M:%S"));
}

BOOL CMdmsUtil::ParseIsoDate(LPCTSTR psz, COleDateTime& dt)
{
    int nYear = 0;
    int nMonth = 0;
    int nDay = 0;

    if (psz == NULL)
        return FALSE;
    if (_stscanf(psz, _T("%d-%d-%d"), &nYear, &nMonth, &nDay) != 3)
        return FALSE;
    if (nYear < 1900 || nYear > 2999)
        return FALSE;
    return dt.SetDate(nYear, nMonth, nDay) == 0;
}

COleDateTime CMdmsUtil::AddDays(const COleDateTime& dt, int nDays)
{
    COleDateTimeSpan span((long)nDays, 0, 0, 0);
    return dt + span;
}

COleDateTime CMdmsUtil::EndOfMonth(int nYear, int nMonth)
{
    COleDateTime first;
    int nNextYear = nYear;
    int nNextMonth = nMonth + 1;

    if (nNextMonth > 12)
    {
        nNextMonth = 1;
        nNextYear++;
    }
    first.SetDate(nNextYear, nNextMonth, 1);
    return AddDays(first, -1);
}

long CMdmsUtil::DaysBetween(const COleDateTime& from, const COleDateTime& to)
{
    COleDateTime a(from.GetYear(), from.GetMonth(), from.GetDay(), 0, 0, 0);
    COleDateTime b(to.GetYear(), to.GetMonth(), to.GetDay(), 0, 0, 0);
    COleDateTimeSpan span = b - a;
    double d = span.GetTotalDays();

    return (long)(d < 0 ? d - 0.5 : d + 0.5);
}

COleDateTime CMdmsUtil::Today()
{
    COleDateTime now = COleDateTime::GetCurrentTime();
    return COleDateTime(now.GetYear(), now.GetMonth(), now.GetDay(), 0, 0, 0);
}

/////////////////////////////////////////////////////////////////////////////
// validation

BOOL CMdmsUtil::IsValidEmail(LPCTSTR psz)
{
    CString str = Trim(psz);
    int nAt = str.Find('@');
    int nDot;
    int i;

    if (nAt < 1 || str.Find('@', nAt + 1) >= 0)
        return FALSE;
    for (i = 0; i < str.GetLength(); i++)
    {
        if (str[i] == ' ' || str[i] == ',' || str[i] == ';')
            return FALSE;
    }
    nDot = str.ReverseFind('.');
    if (nDot < nAt + 2 || nDot >= str.GetLength() - 1)
        return FALSE;
    return TRUE;
}

TCHAR CMdmsUtil::Ean13CheckDigit(LPCTSTR pszBody12)
{
    int nSum = 0;
    int i;

    if (pszBody12 == NULL || lstrlen(pszBody12) != 12)
        return '?';
    for (i = 0; i < 12; i++)
    {
        TCHAR ch = pszBody12[i];
        if (ch < '0' || ch > '9')
            return '?';
        nSum += (ch - '0') * ((i % 2) ? 3 : 1);
    }
    return (TCHAR)('0' + (10 - nSum % 10) % 10);
}

BOOL CMdmsUtil::IsValidEan13(LPCTSTR psz13)
{
    CString str(psz13 != NULL ? psz13 : _T(""));
    TCHAR chCheck;

    if (str.GetLength() != 13)
        return FALSE;
    chCheck = Ean13CheckDigit(str.Left(12));
    return chCheck != '?' && chCheck == str[12];
}

BOOL CMdmsUtil::IsValidSku(LPCTSTR psz)
{
    int nLen;
    int i;

    if (psz == NULL)
        return FALSE;
    nLen = lstrlen(psz);
    if (nLen < 3 || nLen > 16)
        return FALSE;
    for (i = 0; i < nLen; i++)
    {
        TCHAR ch = psz[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '-'))
            return FALSE;
    }
    return TRUE;
}

BOOL CMdmsUtil::IsValidPostalCode(LPCTSTR psz)
{
    CString str = Trim(psz);
    int i;

    if (str.GetLength() < 3 || str.GetLength() > 12)
        return FALSE;
    for (i = 0; i < str.GetLength(); i++)
    {
        TCHAR ch = str[i];
        if (!((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == '-' || ch == ' '))
            return FALSE;
    }
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// file system / environment

CString CMdmsUtil::GetModuleDirectory()
{
    TCHAR szPath[MAX_PATH + 1];
    CString str;
    int nSlash;

    szPath[0] = '\0';
    GetModuleFileName(NULL, szPath, MAX_PATH);
    str = szPath;
    nSlash = str.ReverseFind('\\');
    if (nSlash >= 0)
        str = str.Left(nSlash + 1);
    return str;
}

CString CMdmsUtil::CombinePath(LPCTSTR pszDir, LPCTSTR pszName)
{
    CString str(pszDir != NULL ? pszDir : _T(""));

    if (!str.IsEmpty() && str[str.GetLength() - 1] != '\\' && str[str.GetLength() - 1] != '/')
        str += '\\';
    str += (pszName != NULL ? pszName : _T(""));
    return str;
}

BOOL CMdmsUtil::FileExists(LPCTSTR pszPath)
{
    DWORD dwAttr;

    if (pszPath == NULL || *pszPath == '\0')
        return FALSE;
    dwAttr = GetFileAttributes(pszPath);
    return dwAttr != 0xFFFFFFFF;
}

BOOL CMdmsUtil::EnsureDirectory(LPCTSTR pszDir)
{
    CString str(pszDir != NULL ? pszDir : _T(""));
    int nPos = 0;
    CString strPart;

    if (str.IsEmpty())
        return FALSE;
    if (FileExists(str))
        return TRUE;
    while (nPos >= 0 && nPos < str.GetLength())
    {
        nPos = str.Find('\\', nPos + 1);
        if (nPos < 0)
            strPart = str;
        else
            strPart = str.Left(nPos);
        if (strPart.GetLength() > 2 && !FileExists(strPart))
            CreateDirectory(strPart, NULL);
    }
    return FileExists(str);
}

CString CMdmsUtil::GetWorkstationName()
{
    TCHAR szName[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD dwSize = MAX_COMPUTERNAME_LENGTH + 1;

    szName[0] = '\0';
    if (!GetComputerName(szName, &dwSize))
        return _T("UNKNOWN");
    return szName;
}

CString CMdmsUtil::GetWindowsUserName()
{
    TCHAR szName[256];
    DWORD dwSize = 256;

    szName[0] = '\0';
    if (!GetUserName(szName, &dwSize))
        return _T("");
    return szName;
}
