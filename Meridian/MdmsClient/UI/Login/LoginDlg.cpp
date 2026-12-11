// LoginDlg.cpp : implementation of CLoginDlg.
//
#include "stdafx.h"
#include "UI/Login/LoginDlg.h"
#include "MdmsBusiness/Services/ClientFacade.h"
#include "MdmsCommon/Infrastructure/MdmsConfig.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CLoginDlg::CLoginDlg(CWnd* pParent)
    : CDialog(CLoginDlg::IDD, pParent)
{
    m_bMustChange = FALSE;
}

BEGIN_MESSAGE_MAP(CLoginDlg, CDialog)
    //{{AFX_MSG_MAP(CLoginDlg)
    ON_WM_CTLCOLOR()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CLoginDlg::OnInitDialog()
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();
    CString strUser;
    CWnd* pFocus;

    CDialog::OnInitDialog();

    strUser = pCfg->GetString(_T("Demo"), _T("DefaultUser"), _T(""));
    SetDlgItemText(IDC_LOGIN_USER, strUser);
    if (pCfg->GetBool(_T("Demo"), _T("ShowLoginHint"), FALSE))
    {
        SetDlgItemText(IDC_LOGIN_HINT,
                       _T("Demo data. Accounts: admin, clerk1, service1, whse1,\r\n")
                       _T("purch1, credit1, salesmgr1, auditor1.\r\n")
                       _T("Password for all of them: Demo#2001"));
    }
    if (!m_strNotice.IsEmpty())
        SetDlgItemText(IDC_LOGIN_ERROR, m_strNotice);

    if (strUser.IsEmpty())
        pFocus = GetDlgItem(IDC_LOGIN_USER);
    else
        pFocus = GetDlgItem(IDC_LOGIN_PASSWORD);
    if (pFocus != NULL)
        pFocus->SetFocus();
    return FALSE;
}

void CLoginDlg::ShowError(LPCTSTR pszText)
{
    SetDlgItemText(IDC_LOGIN_ERROR, pszText);
}

void CLoginDlg::OnOK()
{
    CString strUser;
    CString strPassword;
    CString strError;
    BOOL bMustChange = FALSE;
    BOOL bOk;

    GetDlgItemText(IDC_LOGIN_USER, strUser);
    GetDlgItemText(IDC_LOGIN_PASSWORD, strPassword);
    strUser = CMdmsUtil::Trim(strUser);
    if (strUser.IsEmpty())
    {
        ShowError(_T("Enter your user name."));
        GetDlgItem(IDC_LOGIN_USER)->SetFocus();
        return;
    }

    {
        CWaitCursor wait;
        bOk = CClientFacade::Instance()->Login(strUser, strPassword, strError, bMustChange);
    }
    strPassword.Empty();
    SetDlgItemText(IDC_LOGIN_PASSWORD, _T(""));
    if (!bOk)
    {
        ShowError(strError);
        GetDlgItem(IDC_LOGIN_PASSWORD)->SetFocus();
        return;
    }
    m_bMustChange = bMustChange;
    CDialog::OnOK();
}

HBRUSH CLoginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

    if (pWnd->GetDlgCtrlID() == IDC_LOGIN_ERROR)
        pDC->SetTextColor(RGB(218, 30, 40));
    return hbr;
}
