// FindDlg.cpp : implementation of CFindDlg.
//
#include "stdafx.h"
#include "UI/Common/FindDlg.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CFindDlg::CFindDlg(LPCTSTR pszText, CWnd* pParent)
    : CDialog(CFindDlg::IDD, pParent)
{
    m_strText = (pszText != NULL) ? pszText : _T("");
}

BEGIN_MESSAGE_MAP(CFindDlg, CDialog)
    //{{AFX_MSG_MAP(CFindDlg)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CFindDlg::OnInitDialog()
{
    CEdit* pEdit;

    CDialog::OnInitDialog();
    SetDlgItemText(IDC_FIND_TEXT, m_strText);
    pEdit = (CEdit*)GetDlgItem(IDC_FIND_TEXT);
    if (pEdit != NULL)
    {
        pEdit->SetFocus();
        pEdit->SetSel(0, -1);
    }
    return FALSE;
}

void CFindDlg::OnOK()
{
    GetDlgItemText(IDC_FIND_TEXT, m_strText);
    m_strText = CMdmsUtil::Trim(m_strText);
    CDialog::OnOK();
}
