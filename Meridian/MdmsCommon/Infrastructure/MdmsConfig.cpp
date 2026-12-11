// MdmsConfig.cpp : implementation of CMdmsConfig.
//
#include "stdafx.h"
#include "Infrastructure/MdmsConfig.h"
#include "Infrastructure/MdmsUtil.h"
#include "MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCriticalSection g_csConfig;
static CMdmsConfig*     g_pConfig = NULL;

CMdmsConfig::CMdmsConfig()
{
    m_bLoaded = FALSE;
}

CMdmsConfig* CMdmsConfig::Instance()
{
    CSingleLock lock(&g_csConfig, TRUE);

    if (g_pConfig == NULL)
        g_pConfig = new CMdmsConfig;
    return g_pConfig;
}

CString CMdmsConfig::ResolvePath(LPCTSTR pszPath) const
{
    CString strPath(pszPath != NULL ? pszPath : _T(""));
    CString strDir = CMdmsUtil::GetModuleDirectory();
    CString strTry;
    int nLevel;
    int nSlash;

    if (strPath.IsEmpty())
        return strPath;
    if (strPath.Find(':') >= 0 || strPath.Left(2) == _T("\\\\"))
        return strPath;

    // Walk up from the program folder (e.g. ...\bin\Debug\ -> ...\bin\ -> ...) looking for <dir>\name or <dir>\config\name.
    for (nLevel = 0; nLevel < 8 && !strDir.IsEmpty(); nLevel++)
    {
        strTry = CMdmsUtil::CombinePath(strDir, strPath);
        if (CMdmsUtil::FileExists(strTry))
            return strTry;
        strTry = CMdmsUtil::CombinePath(CMdmsUtil::CombinePath(strDir, _T("config")), strPath);
        if (CMdmsUtil::FileExists(strTry))
            return strTry;
        strDir = strDir.Left(strDir.GetLength() - 1);          // drop the trailing backslash
        nSlash = strDir.ReverseFind('\\');
        if (nSlash < 2)
            break;
        strDir = strDir.Left(nSlash + 1);
    }
    return CMdmsUtil::CombinePath(CMdmsUtil::GetModuleDirectory(), strPath);
}

BOOL CMdmsConfig::Load(LPCTSTR pszPath)
{
    CString strResolved = ResolvePath(pszPath);

    m_strPath = strResolved;
    m_bLoaded = CMdmsUtil::FileExists(strResolved);
    return m_bLoaded;
}

CString CMdmsConfig::GetString(LPCTSTR pszSection, LPCTSTR pszKey, LPCTSTR pszDefault) const
{
    TCHAR szBuf[1024];

    if (m_strPath.IsEmpty())
        return CString(pszDefault != NULL ? pszDefault : _T(""));
    GetPrivateProfileString(pszSection, pszKey, pszDefault != NULL ? pszDefault : _T(""), szBuf, sizeof(szBuf), m_strPath);
    return CMdmsUtil::Trim(szBuf);
}

long CMdmsConfig::GetInt(LPCTSTR pszSection, LPCTSTR pszKey, long lDefault) const
{
    CString strValue = GetString(pszSection, pszKey, _T(""));
    long lValue;

    if (CMdmsUtil::ParseInt(strValue, lValue))
        return lValue;
    return lDefault;
}

BOOL CMdmsConfig::GetBool(LPCTSTR pszSection, LPCTSTR pszKey, BOOL bDefault) const
{
    CString strValue = CMdmsUtil::Upper(GetString(pszSection, pszKey, _T("")));

    if (strValue == _T("1") || strValue == _T("TRUE") || strValue == _T("YES") || strValue == _T("ON"))
        return TRUE;
    if (strValue == _T("0") || strValue == _T("FALSE") || strValue == _T("NO") || strValue == _T("OFF"))
        return FALSE;
    return bDefault;
}

BOOL CMdmsConfig::SetString(LPCTSTR pszSection, LPCTSTR pszKey, LPCTSTR pszValue)
{
    if (m_strPath.IsEmpty())
        return FALSE;
    return WritePrivateProfileString(pszSection, pszKey, pszValue, m_strPath);
}

BOOL CMdmsConfig::SetInt(LPCTSTR pszSection, LPCTSTR pszKey, long lValue)
{
    CString str;

    str.Format(_T("%ld"), lValue);
    return SetString(pszSection, pszKey, str);
}

int CMdmsConfig::GetSection(LPCTSTR pszSection, CStringArray& keysAndValues) const
{
    TCHAR szBuf[8192];
    LPCTSTR p;

    keysAndValues.RemoveAll();
    if (m_strPath.IsEmpty())
        return 0;
    memset(szBuf, 0, sizeof(szBuf));
    GetPrivateProfileSection(pszSection, szBuf, sizeof(szBuf) - 2, m_strPath);
    p = szBuf;
    while (*p != '\0')
    {
        keysAndValues.Add(CString(p));
        p += lstrlen(p) + 1;
    }
    return keysAndValues.GetSize();
}

CString CMdmsConfig::GetDbProfile() const
{
    return CMdmsUtil::Upper(GetString(_T("Database"), _T("Profile"), MDMS_DB_JET));
}

CString CMdmsConfig::GetJetPath() const
{
    CString str = GetString(_T("Database"), _T("JetFile"), _T("data\\meridian.mdb"));

    if (str.Find(':') < 0 && str.Left(2) != _T("\\\\"))
        str = CMdmsUtil::CombinePath(GetBaseDirectory(), str);
    return str;
}

CString CMdmsConfig::GetSqlServer() const
{
    return GetString(_T("Database"), _T("Server"), _T("(local)"));
}

CString CMdmsConfig::GetSqlDatabase() const
{
    return GetString(_T("Database"), _T("Database"), _T("Meridian"));
}

BOOL CMdmsConfig::UseIntegratedSecurity() const
{
    return GetBool(_T("Database"), _T("IntegratedSecurity"), TRUE);
}

int CMdmsConfig::GetCommandTimeout() const
{
    return (int)GetInt(_T("Database"), _T("CommandTimeoutSec"), 30);
}

CString CMdmsConfig::GetLogDirectory() const
{
    CString str = GetString(_T("Logging"), _T("Directory"), _T("logs"));

    if (str.Find(':') < 0 && str.Left(2) != _T("\\\\"))
        str = CMdmsUtil::CombinePath(GetBaseDirectory(), str);
    return str;
}

int CMdmsConfig::GetIdleMinutes() const
{
    return (int)GetInt(_T("Session"), _T("IdleMinutes"), MDMS_DEFAULT_IDLE_MINUTES);
}

CString CMdmsConfig::GetBaseDirectory() const
{
    CString str = m_strPath;
    CString strLower;
    int nSlash = str.ReverseFind('\\');

    if (nSlash < 0)
        return CMdmsUtil::GetModuleDirectory();
    str = str.Left(nSlash + 1);
    // The ini lives in <root>\config\; relative data and log paths are relative to <root>.
    strLower = str;
    strLower.MakeLower();
    if (strLower.GetLength() > 8 && strLower.Right(8) == _T("\\config\\"))
        str = str.Left(str.GetLength() - 7);
    return str;
}

BOOL CMdmsConfig::ParseLine(LPCTSTR pszLine, CString& strKey, CString& strValue)
{
    CString str = CMdmsUtil::Trim(pszLine);
    int nEq;

    strKey.Empty();
    strValue.Empty();
    if (str.IsEmpty() || str[0] == ';' || str[0] == '[')
        return FALSE;
    nEq = str.Find('=');
    if (nEq < 1)
        return FALSE;
    strKey = CMdmsUtil::Trim(str.Left(nEq));
    strValue = CMdmsUtil::Trim(str.Mid(nEq + 1));
    return TRUE;
}
