// Logger.h : thread-safe daily rolling file logger.
//
// Line format:  2001-09-14 09:12:44 [INFO ] [T0F2C] [user@WH01] Component - message
// Never pass passwords, salts or hashes to the logger.
//
#if !defined(MDMS_LOGGER_H__INCLUDED_)
#define MDMS_LOGGER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum ELogLevel
{
    MDMS_LOG_DEBUG = 0,
    MDMS_LOG_INFO  = 1,
    MDMS_LOG_WARN  = 2,
    MDMS_LOG_ERROR = 3
};

class MDMSCOMMON_API CLogger
{
public:
    // Process-wide instance (created on first use, protected by a critical section).
    static CLogger* Instance();

    // pszDirectory: folder for mdms-YYYYMMDD.log files (created if missing).
    void    Open(LPCTSTR pszDirectory, ELogLevel eMinLevel, int nRetentionDays);
    void    Close();
    void    SetMinLevel(ELogLevel e);
    ELogLevel GetMinLevel() const { return m_eMinLevel; }
    void    SetContext(LPCTSTR pszUser, LPCTSTR pszWarehouse);   // "[user@WH01]" part of each line
    void    SetAlertWindow(HWND hWnd);                           // receives WM_MDMS_LOG_ALERT for WARN and above

    void    Write(ELogLevel e, LPCTSTR pszComponent, LPCTSTR pszMessage);
    void    WriteF(ELogLevel e, LPCTSTR pszComponent, LPCTSTR pszFormat, ...);

    // Deletes log files older than the retention period; returns number deleted.
    int     PurgeOld();

    CString GetCurrentLogPath();
    static CString FormatLine(const COleDateTime& dt, ELogLevel e, DWORD dwThread, LPCTSTR pszContext,
                              LPCTSTR pszComponent, LPCTSTR pszMessage);
    static LPCTSTR LevelName(ELogLevel e);
    static ELogLevel ParseLevel(LPCTSTR psz, ELogLevel eDefault);

protected:
    CLogger();
    CLogger(const CLogger&);                   // not copyable (holds a critical section)
    CLogger& operator=(const CLogger&);
    CString PathForDate(const COleDateTime& dt) const;

    CCriticalSection m_cs;
    CString   m_strDir;
    CString   m_strUser;
    CString   m_strWarehouse;
    ELogLevel m_eMinLevel;
    int       m_nRetentionDays;
    HWND      m_hAlertWnd;
    BOOL      m_bOpen;
};

// Writes "Component - start" on construction and "done in N ms" on destruction.
class MDMSCOMMON_API CServiceTimer
{
public:
    CServiceTimer(LPCTSTR pszComponent, LPCTSTR pszOperation);
    ~CServiceTimer();
    DWORD ElapsedMs() const;
private:
    CString m_strComponent;
    CString m_strOperation;
    DWORD   m_dwStart;
};

#define MDMS_LOG_I(comp, msg)   CLogger::Instance()->Write(MDMS_LOG_INFO,  comp, msg)
#define MDMS_LOG_W(comp, msg)   CLogger::Instance()->Write(MDMS_LOG_WARN,  comp, msg)
#define MDMS_LOG_E(comp, msg)   CLogger::Instance()->Write(MDMS_LOG_ERROR, comp, msg)
#define MDMS_LOG_D(comp, msg)   CLogger::Instance()->Write(MDMS_LOG_DEBUG, comp, msg)

#endif // !defined(MDMS_LOGGER_H__INCLUDED_)
