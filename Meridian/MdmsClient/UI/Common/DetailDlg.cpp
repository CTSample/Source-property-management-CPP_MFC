// DetailDlg.cpp : implementation of CDetailDlg.
//
#include "stdafx.h"
#include "UI/Common/DetailDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDetailDlg::CDetailDlg(LPCTSTR pszTitle, LPCTSTR pszText, CWnd* pParent)
    : CDialog(CDetailDlg::IDD, pParent)
{
    m_strTitle = (pszTitle != NULL) ? pszTitle : _T("Details");
    m_strText = (pszText != NULL) ? pszText : _T("");
}

BEGIN_MESSAGE_MAP(CDetailDlg, CDialog)
    //{{AFX_MSG_MAP(CDetailDlg)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CDetailDlg::OnInitDialog()
{
    CWnd* pEdit;

    CDialog::OnInitDialog();
    SetWindowText(m_strTitle);
    m_font.CreatePointFont(90, _T("Courier New"));
    pEdit = GetDlgItem(IDC_DETAIL_TEXT);
    if (pEdit != NULL)
    {
        pEdit->SetFont(&m_font);
        pEdit->SetWindowText(m_strText);
    }
    GetDlgItem(IDOK)->SetFocus();
    return FALSE;
}
