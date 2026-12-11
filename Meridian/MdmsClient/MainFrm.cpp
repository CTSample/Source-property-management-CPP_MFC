// MainFrm.cpp : implementation of CMainFrame.
//
#include "stdafx.h"
#include "MainFrm.h"
#include "MdmsClient.h"
#include "UI/Login/ChangePwdDlg.h"
#include "MdmsBusiness/Services/ClientFacade.h"
#include "MdmsBusiness/Security/MdmsSession.h"
#include "MdmsBusiness/Security/PermissionChecker.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MDMS_TIMER_CLOCK    1

static UINT g_indicators[] =
{
    ID_SEPARATOR,               // status line
    ID_INDICATOR_USER,
    ID_INDICATOR_ROLE,
    ID_INDICATOR_DB,
    ID_INDICATOR_CLOCK
};

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
    //{{AFX_MSG_MAP(CMainFrame)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_TIMER()
    ON_COMMAND(ID_NAV_DASHBOARD, &CMainFrame::OnNavDashboard)
    ON_COMMAND_RANGE(ID_NAV_CUSTOMERS, ID_NAV_WAREHOUSES, &CMainFrame::OnNavGrid)
    ON_UPDATE_COMMAND_UI_RANGE(ID_NAV_CUSTOMERS, ID_NAV_WAREHOUSES, &CMainFrame::OnUpdateNavGrid)
    ON_COMMAND(ID_FILE_SIGNOUT, &CMainFrame::OnFileSignout)
    ON_COMMAND(ID_FILE_CHANGEPWD, &CMainFrame::OnFileChangePwd)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
{
    m_bSigningOut = FALSE;
}

CMainFrame::~CMainFrame()
{
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    return CMDIFrameWnd::PreCreateWindow(cs);
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    if (!m_wndStatusBar.Create(this) ||
        !m_wndStatusBar.SetIndicators(g_indicators, sizeof(g_indicators) / sizeof(UINT)))
        return -1;
    m_wndStatusBar.SetPaneInfo(1, ID_INDICATOR_USER, SBPS_NORMAL, 230);
    m_wndStatusBar.SetPaneInfo(2, ID_INDICATOR_ROLE, SBPS_NORMAL, 170);
    m_wndStatusBar.SetPaneInfo(3, ID_INDICATOR_DB, SBPS_NORMAL, 150);
    m_wndStatusBar.SetPaneInfo(4, ID_INDICATOR_CLOCK, SBPS_NORMAL, 140);
    SetTimer(MDMS_TIMER_CLOCK, 1000, NULL);
    return 0;
}

void CMainFrame::OnDestroy()
{
    KillTimer(MDMS_TIMER_CLOCK);
    CMDIFrameWnd::OnDestroy();
}

void CMainFrame::RefreshStatusBar()
{
    CMdmsSession* pSession = CMdmsSession::Instance();

    if (m_wndStatusBar.GetSafeHwnd() == NULL)
        return;
    m_wndStatusBar.SetPaneText(1, pSession->GetUserName() + _T(" - ") + pSession->GetFullName());
    m_wndStatusBar.SetPaneText(2, pSession->GetRolesText());
    m_wndStatusBar.SetPaneText(3, CClientFacade::Instance()->DescribeDatabaseShort());
    m_wndStatusBar.SetPaneText(4, CMdmsUtil::FormatIsoDateTime(COleDateTime::GetCurrentTime()));
}

void CMainFrame::OnTimer(UINT_PTR_COMPAT nIDEvent)
{
    CMdmsSession* pSession = CMdmsSession::Instance();
    CMdmsClientApp* pApp = (CMdmsClientApp*)AfxGetApp();
    long lLimit;
    long lRemaining;
    CString str;

    if (nIDEvent != MDMS_TIMER_CLOCK)
    {
        CMDIFrameWnd::OnTimer(nIDEvent);
        return;
    }
    if (m_bSigningOut || !pSession->IsLoggedIn())
        return;
    m_wndStatusBar.SetPaneText(4, CMdmsUtil::FormatIsoDateTime(COleDateTime::GetCurrentTime()));

    lLimit = (long)pApp->m_nIdleMinutes * 60L;
    if (lLimit <= 0)
        return;
    lRemaining = lLimit - pSession->GetIdleSeconds();
    if (lRemaining <= 0)
    {
        str.Format(_T("You were signed out after %d minutes without activity."), pApp->m_nIdleMinutes);
        SignOutAndPrompt(str);
    }
    else if (lRemaining <= 60)
    {
        str.Format(_T("Signing out in %ld seconds because of inactivity - press any key to stay signed in."), lRemaining);
        SetMessageText(str);
    }
}

void CMainFrame::SignOutAndPrompt(LPCTSTR pszNotice)
{
    CMdmsClientApp* pApp = (CMdmsClientApp*)AfxGetApp();

    if (m_bSigningOut)
        return;
    m_bSigningOut = TRUE;
    pApp->CloseAllDocuments(FALSE);
    CClientFacade::Instance()->Logout();
    if (!pApp->SignIn(pszNotice))
    {
        m_bSigningOut = FALSE;
        PostMessage(WM_CLOSE);
        return;
    }
    RefreshStatusBar();
    pApp->OpenScreen(-1);
    m_bSigningOut = FALSE;
}

void CMainFrame::OnFileSignout()
{
    SignOutAndPrompt(NULL);
}

void CMainFrame::OnFileChangePwd()
{
    CChangePwdDlg dlg(this);

    if (dlg.DoModal() == IDOK)
        SetMessageText(_T("Your password was changed."));
}

void CMainFrame::OnNavDashboard()
{
    ((CMdmsClientApp*)AfxGetApp())->OpenScreen(-1);
}

void CMainFrame::OnNavGrid(UINT nID)
{
    ((CMdmsClientApp*)AfxGetApp())->OpenScreen((int)nID - ID_NAV_CUSTOMERS);
}

void CMainFrame::OnUpdateNavGrid(CCmdUI* pCmdUI)
{
    EGridKind eKind = (EGridKind)((int)pCmdUI->m_nID - ID_NAV_CUSTOMERS);

    pCmdUI->Enable(CPermissionChecker::Has(CClientFacade::GridPermission(eKind)));
}
