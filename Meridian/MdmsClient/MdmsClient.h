// MdmsClient.h : the Meridian DMS desktop client (MDI application).
//
// Start-up order: configuration -> log -> database connection -> modal sign-in -> main window -> dashboard.
// All data comes through CClientFacade (business tier); this project never touches the database classes.
//
#if !defined(MDMS_MDMSCLIENT_H__INCLUDED_)
#define MDMS_MDMSCLIENT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CMdmsDoc;

class CMdmsClientApp : public CWinApp
{
public:
    CMdmsClientApp();

    // Opens (or activates) a screen: nKind = -1 for the dashboard, otherwise an EGridKind value.
    CMdmsDoc* OpenScreen(int nKind);

    // Shows the modal sign-in dialog (and the forced password change, if required).
    // Returns FALSE when the user cancels, which ends the program.
    BOOL      SignIn(LPCTSTR pszNotice);

    int                 m_nPendingKind;     // read by CMdmsDoc::OnNewDocument for the window being created
    int                 m_nIdleMinutes;     // automatic sign-out after this many idle minutes
    CMultiDocTemplate*  m_pDashTemplate;
    CMultiDocTemplate*  m_pGridTemplate;

    //{{AFX_VIRTUAL(CMdmsClientApp)
    public:
    virtual BOOL InitInstance();
    virtual int  ExitInstance();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(CMdmsClientApp)
    afx_msg void OnAppAbout();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

extern CMdmsClientApp theApp;

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_MDMSCLIENT_H__INCLUDED_)
