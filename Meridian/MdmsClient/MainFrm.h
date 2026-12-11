// MainFrm.h : the MDI main window: menus, status bar, clock, idle sign-out and navigation commands.
//
#if !defined(MDMS_MAINFRM_H__INCLUDED_)
#define MDMS_MAINFRM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CMainFrame : public CMDIFrameWnd
{
    DECLARE_DYNAMIC(CMainFrame)
public:
    CMainFrame();
    virtual ~CMainFrame();

    void RefreshStatusBar();                          // user, roles, database, clock panes
    void SignOutAndPrompt(LPCTSTR pszNotice);         // closes the windows, signs out and shows the sign-in dialog again

    //{{AFX_VIRTUAL(CMainFrame)
    public:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    //}}AFX_VIRTUAL

protected:
    CStatusBar  m_wndStatusBar;
    BOOL        m_bSigningOut;

    //{{AFX_MSG(CMainFrame)
    afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDestroy();
    afx_msg void OnTimer(UINT_PTR_COMPAT nIDEvent);
    afx_msg void OnNavDashboard();
    afx_msg void OnNavGrid(UINT nID);
    afx_msg void OnUpdateNavGrid(CCmdUI* pCmdUI);
    afx_msg void OnFileSignout();
    afx_msg void OnFileChangePwd();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_MAINFRM_H__INCLUDED_)
