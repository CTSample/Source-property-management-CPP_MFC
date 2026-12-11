// MdmsMessages.h : private window messages (WM_MDMS_*).  See docs/messaging.md for the contract of each.
//
#if !defined(MDMS_MESSAGES_H__INCLUDED_)
#define MDMS_MESSAGES_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define WM_MDMS_BASE             (WM_APP + 0x100)

// wParam = MDMS_EV_* event id, lParam = primary key of the changed row (0 = whole table).
// Posted by CEventHub::Publish to every subscribed window.
#define WM_MDMS_EVENT            (WM_MDMS_BASE + 1)

// Worker thread -> UI.  wParam = job id, lParam = percent complete (0..100).
#define WM_MDMS_JOB_PROGRESS     (WM_MDMS_BASE + 2)

// Worker thread -> UI.  wParam = job id, lParam = (LPARAM)new CString (receiver deletes it).
#define WM_MDMS_JOB_DONE         (WM_MDMS_BASE + 3)

// Worker thread -> UI.  wParam = 0, lParam = (LPARAM)new CString status text (receiver deletes it).
#define WM_MDMS_STATUS_TEXT      (WM_MDMS_BASE + 4)

// Session changed (login/logout/permission refresh).  wParam = 1 logged in, 0 logged out.
#define WM_MDMS_SESSION_CHANGED  (WM_MDMS_BASE + 5)

// Document views refresh themselves.  wParam = MDMS_EV_* id, lParam = key.
#define WM_MDMS_REFRESH_VIEW     (WM_MDMS_BASE + 6)

// Idle timer in CMainFrame: wParam = seconds left before automatic logout.
#define WM_MDMS_IDLE_WARNING     (WM_MDMS_BASE + 7)

// Posted by the logger when a record at WARN or above was written (lParam = level).
#define WM_MDMS_LOG_ALERT        (WM_MDMS_BASE + 8)

#endif // !defined(MDMS_MESSAGES_H__INCLUDED_)
