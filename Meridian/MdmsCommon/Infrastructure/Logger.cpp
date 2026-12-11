// Logger.cpp : implementation of CLogger and CServiceTimer.
//
#include "stdafx.h"
#include <stdarg.h>
#include "Infrastructure/Logger.h"
#include "Infrastructure/MdmsUtil.h"
#include "MdmsMessages.h"
#include "MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCriticalSection g_csInstance;
static CLogger*         g_pLogger = NULL;

CLogger::CLogger()
{
    m_eMinLevel = MDMS_LOG_INFO;
    m_nRetentionDays = MDMS_DEFAULT_LOG_RETENTION;
    m_hAlertWnd = NULL;
    m_bOpen = FALSE;
}

CLogger* CLogger::Instance()
{
    CSingleLock lock(&g_csInstance, TRUE);

    if (g_pLogger == NULL)
        g_pLogger = new CLogger;
    return g_pLogger;
}

void CLogger::Open(LPCTSTR pszDirectory, ELogLevel eMinLevel, int nRetentionDays)
{
    CSingleLock lock(&m_cs, TRUE);

    m_strDir = (pszDirectory != NULL) ? pszDirectory : _T("");
    m_eMinLevel = eMinLevel;
    m_nRetentionDays = (nRetentionDays > 0) ? nRetentionDays : MDMS_DEFAULT_LOG_RETENTION;
    if (!m_strDir.IsEmpty())
        CMdmsUtil::EnsureDirectory(m_strDir);
    m_bOpen = !m_strDir.IsEmpty();
}

void CLogger::Close()
{
    CSingleLock lock(&m_cs, TRUE);
    m_bOpen = FALSE;
}

void CLogger::SetMinLevel(ELogLevel e)
{
    CSingleLock lock(&m_cs, TRUE);
    m_eMinLevel = e;
}

void CLogger::SetContext(LPCTSTR pszUser, LPCTSTR pszWarehouse)
{
    CSingleLock lock(&m_cs, TRUE);
    m_strUser = (pszUser != NULL) ? pszUser : _T("");
    m_strWarehouse = (pszWarehouse != NULL) ? pszWarehouse : _T("");
}

void CLogger::SetAlertWindow(HWND hWnd)
{
    CSingleLock lock(&m_cs, TRUE);
    m_hAlertWnd = hWnd;
}

LPCTSTR CLogger::LevelName(ELogLevel e)
{
    switch (e)
    {
    case MDMS_LOG_DEBUG: return _T("DEBUG");
    case MDMS_LOG_INFO:  return _T("INFO ");
    case MDMS_LOG_WARN:  return _T("WARN ");
    default:             return _T("ERROR");
    }
}

ELogLevel CLogger::ParseLevel(LPCTSTR psz, ELogLevel eDefault)
{
    CString str = CMdmsUtil::Upper(CMdmsUtil::Trim(psz));

    if (str == _T("DEBUG"))
        return MDMS_LOG_DEBUG;
    if (str == _T("INFO"))
        return MDMS_LOG_INFO;
    if (str == _T("WARN"))
        return MDMS_LOG_WARN;
    if (str == _T("ERROR"))
        return MDMS_LOG_ERROR;
    return eDefault;
}

CString CLogger::FormatLine(const COleDateTime& dt, ELogLevel e, DWORD dwThread, LPCTSTR pszContext,
                            LPCTSTR pszComponent, LPCTSTR pszMessage)
{
    CString str;

    str.Format(_T("%s [%s] [T%04lX] [%s] %s - %s"), (LPCTSTR)CMdmsUtil::FormatIsoDateTime(dt), LevelName(e),
               (unsigned long)(dwThread & 0xFFFF), (pszContext != NULL) ? pszContext : _T(""),
               (pszComponent != NULL) ? pszComponent : _T(""), (pszMessage != NULL) ? pszMessage : _T(""));
    return str;
}

CString CLogger::PathForDate(const COleDateTime& dt) const
{
    CString strName;

    strName.Format(_T("mdms-%04d%02d%02d.log"), dt.GetYear(), dt.GetMonth(), dt.GetDay());
    return CMdmsUtil::CombinePath(m_strDir, strName);
}

CString CLogger::GetCurrentLogPath()
{
    CSingleLock lock(&m_cs, TRUE);
    return PathForDate(COleDateTime::GetCurrentTime());
}

void CLogger::Write(ELogLevel e, LPCTSTR pszComponent, LPCTSTR pszMessage)
{
    CSingleLock lock(&m_cs, TRUE);
    COleDateTime now = COleDateTime::GetCurrentTime();
    CString strContext;
    CString strLine;
    CStdioFile file;
    HWND hAlert = NULL;

    if (!m_bOpen || e < m_eMinLevel)
        return;
    if (m_strUser.IsEmpty())
        strContext = _T("-");
    else
        strContext = m_strUser + _T("@") + m_strWarehouse;
    strLine = FormatLine(now, e, GetCurrentThreadId(), strContext, pszComponent, pszMessage);
    if (file.Open(PathForDate(now), CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate | CFile::shareDenyWrite))
    {
        file.SeekToEnd();
        file.WriteString(strLine + _T("\r\n"));
        file.Close();
    }
    if (e >= MDMS_LOG_WARN)
        hAlert = m_hAlertWnd;
    lock.Unlock();
    if (hAlert != NULL && ::IsWindow(hAlert))
        ::PostMessage(hAlert, WM_MDMS_LOG_ALERT, 0, (LPARAM)e);
}

void CLogger::WriteF(ELogLevel e, LPCTSTR pszComponent, LPCTSTR pszFormat, ...)
{
    TCHAR szBuf[1024];
    va_list args;

    if (e < m_eMinLevel)
        return;
    va_start(args, pszFormat);
    _vsnprintf(szBuf, sizeof(szBuf) - 1, pszFormat, args);
    va_end(args);
    szBuf[sizeof(szBuf) - 1] = '\0';
    Write(e, pszComponent, szBuf);
}

int CLogger::PurgeOld()
{
    CSingleLock lock(&m_cs, TRUE);
    CFileFind finder;
    CString strPattern = CMdmsUtil::CombinePath(m_strDir, _T("mdms-*.log"));
    COleDateTime cutoff = CMdmsUtil::AddDays(CMdmsUtil::Today(), -m_nRetentionDays);
    BOOL bMore;
    int nDeleted = 0;

    if (!m_bOpen)
        return 0;
    bMore = finder.FindFile(strPattern);
    while (bMore)
    {
        CTime tm;
        bMore = finder.FindNextFile();
        if (finder.GetLastWriteTime(tm))
        {
            COleDateTime written(tm.GetYear(), tm.GetMonth(), tm.GetDay(), 0, 0, 0);
            if (written < cutoff && DeleteFile(finder.GetFilePath()))
                nDeleted++;
        }
    }
    finder.Close();
    return nDeleted;
}

/////////////////////////////////////////////////////////////////////////////
// CServiceTimer

CServiceTimer::CServiceTimer(LPCTSTR pszComponent, LPCTSTR pszOperation)
{
    m_strComponent = (pszComponent != NULL) ? pszComponent : _T("");
    m_strOperation = (pszOperation != NULL) ? pszOperation : _T("");
    m_dwStart = GetTickCount();
    CLogger::Instance()->Write(MDMS_LOG_DEBUG, m_strComponent, m_strOperation + _T(" start"));
}

CServiceTimer::~CServiceTimer()
{
    CString str;

    str.Format(_T("%s done in %lu ms"), (LPCTSTR)m_strOperation, (unsigned long)ElapsedMs());
    CLogger::Instance()->Write(MDMS_LOG_DEBUG, m_strComponent, str);
}

DWORD CServiceTimer::ElapsedMs() const
{
    return GetTickCount() - m_dwStart;
}
