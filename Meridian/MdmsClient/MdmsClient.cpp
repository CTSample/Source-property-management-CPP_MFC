// MdmsClient.cpp : implementation of CMdmsClientApp.
//
#include "stdafx.h"
#include "MdmsClient.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "Documents/MdmsDoc.h"
#include "UI/Home/DashboardView.h"
#include "UI/Common/GridView.h"
#include "UI/Login/LoginDlg.h"
#include "UI/Login/ChangePwdDlg.h"
#include "MdmsBusiness/Services/ClientFacade.h"
#include "MdmsBusiness/Security/MdmsSession.h"
#include "MdmsCommon/Infrastructure/Logger.h"
#include "MdmsCommon/Infrastructure/MdmsConfig.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// About box

class CAboutDlg : public CDialog
{
public:
    CAboutDlg() : CDialog(IDD_ABOUT) {}

protected:
    virtual BOOL OnInitDialog();
};

BOOL CAboutDlg::OnInitDialog()
{
    CString str;
    CClientFacade* pFacade = CClientFacade::Instance();

    CDialog::OnInitDialog();
    str = CString(MDMS_PRODUCT_NAME) + _T("  version ") + MDMS_VERSION_STRING + _T("\r\n");
    str += CString(MDMS_COMPANY_NAME) + _T(" - demonstration build with fake data\r\n\r\n");
    str += _T("Database : ") + pFacade->DescribeDatabase() + _T("\r\n");
    str += _T("User     : ") + CMdmsSession::Instance()->GetUserName() + _T(" (") + CMdmsSession::Instance()->GetRolesText() + _T(")\r\n");
    str += _T("Computer : ") + CMdmsSession::Instance()->GetWorkstation() + _T("\r\n");
    str += _T("Signed in: ") + CMdmsUtil::FormatIsoDateTime(CMdmsSession::Instance()->GetLoginTime());
    SetDlgItemText(IDC_ABOUT_TEXT, str);
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMdmsClientApp

BEGIN_MESSAGE_MAP(CMdmsClientApp, CWinApp)
    //{{AFX_MSG_MAP(CMdmsClientApp)
    ON_COMMAND(ID_APP_ABOUT, &CMdmsClientApp::OnAppAbout)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMdmsClientApp theApp;

CMdmsClientApp::CMdmsClientApp()
{
    m_nPendingKind = -1;
    m_nIdleMinutes = MDMS_DEFAULT_IDLE_MINUTES;
    m_pDashTemplate = NULL;
    m_pGridTemplate = NULL;
}

BOOL CMdmsClientApp::InitInstance()
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();
    CClientFacade* pFacade = CClientFacade::Instance();
    CString strError;
    CMainFrame* pMainFrame;

    InitCommonControls();

    if (!pCfg->Load(_T("MeridianDMS.ini")))
    {
        AfxMessageBox(_T("The configuration file MeridianDMS.ini was not found.\n\nIt is expected in the config folder of the Meridian project."),
                      MB_ICONSTOP);
        return FALSE;
    }
    CLogger::Instance()->Open(pCfg->GetLogDirectory(), CLogger::ParseLevel(pCfg->GetString(_T("Logging"), _T("Level"), _T("INFO")), MDMS_LOG_INFO),
                              (int)pCfg->GetInt(_T("Logging"), _T("RetentionDays"), MDMS_DEFAULT_LOG_RETENTION));
    CLogger::Instance()->PurgeOld();
    CLogger::Instance()->Write(MDMS_LOG_INFO, _T("Client"), _T("Starting Meridian DMS client ") MDMS_VERSION_STRING);

    if (!pFacade->Connect(strError))
    {
        AfxMessageBox(strError, MB_ICONSTOP);
        return FALSE;
    }

    m_pDashTemplate = new CMultiDocTemplate(IDR_MDMSTYPE, RUNTIME_CLASS(CMdmsDoc), RUNTIME_CLASS(CChildFrame),
                                            RUNTIME_CLASS(CDashboardView));
    AddDocTemplate(m_pDashTemplate);
    m_pGridTemplate = new CMultiDocTemplate(IDR_MDMSTYPE, RUNTIME_CLASS(CMdmsDoc), RUNTIME_CLASS(CChildFrame),
                                            RUNTIME_CLASS(CGridView));
    AddDocTemplate(m_pGridTemplate);

    // The modal sign-in comes first; the main window is created only after a successful sign-in.
    if (!SignIn(NULL))
        return FALSE;

    pMainFrame = new CMainFrame;
    if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
        return FALSE;
    m_pMainWnd = pMainFrame;
    pMainFrame->RefreshStatusBar();
    pMainFrame->ShowWindow(m_nCmdShow);
    pMainFrame->UpdateWindow();
    OpenScreen(-1);
    return TRUE;
}

int CMdmsClientApp::ExitInstance()
{
    CClientFacade* pFacade = CClientFacade::Instance();

    pFacade->Logout();
    pFacade->Disconnect();
    CLogger::Instance()->Write(MDMS_LOG_INFO, _T("Client"), _T("Meridian DMS client stopped"));
    CLogger::Instance()->Close();
    return CWinApp::ExitInstance();
}

BOOL CMdmsClientApp::PreTranslateMessage(MSG* pMsg)
{
    // Any keyboard or mouse activity restarts the idle timer of the session.
    if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN ||
        pMsg->message == WM_MOUSEMOVE || pMsg->message == WM_MOUSEWHEEL)
        CMdmsSession::Instance()->Touch();
    return CWinApp::PreTranslateMessage(pMsg);
}

BOOL CMdmsClientApp::SignIn(LPCTSTR pszNotice)
{
    CClientFacade* pFacade = CClientFacade::Instance();
    CString strNotice(pszNotice != NULL ? pszNotice : _T(""));
    BOOL bDone = FALSE;

    // Hide the data windows while nobody is signed in.
    if (m_pMainWnd != NULL)
        m_pMainWnd->ShowWindow(SW_HIDE);

    while (!bDone)
    {
        CLoginDlg dlg(NULL);

        dlg.m_strNotice = strNotice;
        if (dlg.DoModal() != IDOK)
            return FALSE;
        if (dlg.m_bMustChange)
        {
            CChangePwdDlg pwd(NULL);

            pwd.m_bForced = TRUE;
            if (pwd.DoModal() != IDOK)
            {
                pFacade->Logout();
                strNotice = _T("You must choose a new password to continue.");
                continue;
            }
        }
        bDone = TRUE;
    }

    m_nIdleMinutes = pFacade->GetIdleLimitMinutes();
    CMdmsSession::Instance()->Touch();
    if (m_pMainWnd != NULL)
        m_pMainWnd->ShowWindow(SW_SHOW);
    return TRUE;
}

CMdmsDoc* CMdmsClientApp::OpenScreen(int nKind)
{
    CMultiDocTemplate* pTemplate = (nKind < 0) ? m_pDashTemplate : m_pGridTemplate;
    POSITION pos;

    // One window per screen: activate it if it is already open.
    pos = pTemplate->GetFirstDocPosition();
    while (pos != NULL)
    {
        CMdmsDoc* pDoc = (CMdmsDoc*)pTemplate->GetNextDoc(pos);

        if (pDoc->m_nKind == nKind)
        {
            POSITION posView = pDoc->GetFirstViewPosition();
            CView* pView = pDoc->GetNextView(posView);

            if (pView != NULL)
            {
                pView->GetParentFrame()->ActivateFrame();
                return pDoc;
            }
        }
    }
    m_nPendingKind = nKind;
    return (CMdmsDoc*)pTemplate->OpenDocumentFile(NULL);
}

void CMdmsClientApp::OnAppAbout()
{
    CAboutDlg dlg;

    dlg.DoModal();
}
