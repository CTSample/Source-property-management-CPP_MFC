// MdmsConfig.h : typed access to config\MeridianDMS.ini (GetPrivateProfile* API, period-authentic).
//
#if !defined(MDMS_MDMSCONFIG_H__INCLUDED_)
#define MDMS_MDMSCONFIG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class MDMSCOMMON_API CMdmsConfig
{
public:
    static CMdmsConfig* Instance();

    // Loads the INI file.  A relative path is resolved against the executable folder, then ..\config.
    // Returns FALSE (and keeps defaults) when the file cannot be found.
    BOOL    Load(LPCTSTR pszPath);
    BOOL    IsLoaded() const { return m_bLoaded; }
    CString GetPath() const  { return m_strPath; }

    CString GetString(LPCTSTR pszSection, LPCTSTR pszKey, LPCTSTR pszDefault) const;
    long    GetInt(LPCTSTR pszSection, LPCTSTR pszKey, long lDefault) const;
    BOOL    GetBool(LPCTSTR pszSection, LPCTSTR pszKey, BOOL bDefault) const;
    BOOL    SetString(LPCTSTR pszSection, LPCTSTR pszKey, LPCTSTR pszValue);
    BOOL    SetInt(LPCTSTR pszSection, LPCTSTR pszKey, long lValue);

    // Reads every key of a section as "key=value" lines.
    int     GetSection(LPCTSTR pszSection, CStringArray& keysAndValues) const;

    // Convenience accessors for the most used settings.
    CString GetDbProfile() const;          // [Database] Profile=JET|SQLSERVER
    CString GetJetPath() const;            // [Database] JetFile=
    CString GetSqlServer() const;          // [Database] Server=
    CString GetSqlDatabase() const;        // [Database] Database=
    BOOL    UseIntegratedSecurity() const; // [Database] IntegratedSecurity=
    int     GetCommandTimeout() const;     // [Database] CommandTimeoutSec=
    CString GetLogDirectory() const;       // [Logging] Directory=
    int     GetIdleMinutes() const;        // [Session] IdleMinutes=

    // Folder portion of the INI path, with trailing backslash (used to resolve relative data paths).
    CString GetBaseDirectory() const;

    // Parses "Key=Value" lines held in memory (used by unit tests and by the installer).
    static BOOL ParseLine(LPCTSTR pszLine, CString& strKey, CString& strValue);

protected:
    CMdmsConfig();
    CString ResolvePath(LPCTSTR pszPath) const;

    CString m_strPath;
    BOOL    m_bLoaded;
};

#endif // !defined(MDMS_MDMSCONFIG_H__INCLUDED_)
