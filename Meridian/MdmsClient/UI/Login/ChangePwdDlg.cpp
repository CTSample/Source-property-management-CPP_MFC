// ChangePwdDlg.cpp : implementation of CChangePwdDlg.
//
#include "stdafx.h"
#include "UI/Login/ChangePwdDlg.h"
#include "MdmsBusiness/Services/ClientFacade.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CChangePwdDlg::CChangePwdDlg(CWnd* pParent)
    : CDialog(CChangePwdDlg::IDD, pParent)
{
    m_bForced = FALSE;
}

BEGIN_MESSAGE_MAP(CChangePwdDlg, CDialog)
    //{{AFX_MSG_MAP(CChangePwdDlg)
    ON_WM_CTLCOLOR()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CChangePwdDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    if (m_bForced)
        SetDlgItemText(IDC_PWD_INFO, _T("You must choose a new password before you can continue."));
    else
        SetDlgItemText(IDC_PWD_INFO, _T("At least 6 characters, with a letter and a digit or symbol."));
    return TRUE;
}

void CChangePwdDlg::OnOK()
{
    CString strOld;
    CString strNew;
    CString strConfirm;
    CString strError;
    BOOL bOk;

    GetDlgItemText(IDC_PWD_OLD, strOld);
    GetDlgItemText(IDC_PWD_NEW, strNew);
    GetDlgItemText(IDC_PWD_CONFIRM, strConfirm);
    if (strNew != strConfirm)
    {
        SetDlgItemText(IDC_PWD_ERROR, _T("The new password and its confirmation are different."));
        GetDlgItem(IDC_PWD_CONFIRM)->SetFocus();
        return;
    }
    {
        CWaitCursor wait;
        bOk = CClientFacade::Instance()->ChangePassword(strOld, strNew, strError);
    }
    strOld.Empty();
    strNew.Empty();
    strConfirm.Empty();
    if (!bOk)
    {
        SetDlgItemText(IDC_PWD_ERROR, strError);
        SetDlgItemText(IDC_PWD_OLD, _T(""));
        GetDlgItem(IDC_PWD_OLD)->SetFocus();
        return;
    }
    CDialog::OnOK();
}

HBRUSH CChangePwdDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

    if (pWnd->GetDlgCtrlID() == IDC_PWD_ERROR)
        pDC->SetTextColor(RGB(218, 30, 40));
    return hbr;
}
