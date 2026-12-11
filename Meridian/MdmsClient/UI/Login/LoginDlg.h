// LoginDlg.h : the modal sign-in dialog.  It signs in through CClientFacade inside OnOK, so a wrong password
// shows a message and keeps the dialog open instead of closing it.
//
#if !defined(MDMS_LOGINDLG_H__INCLUDED_)
#define MDMS_LOGINDLG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CLoginDlg : public CDialog
{
public:
    CLoginDlg(CWnd* pParent = NULL);

    //{{AFX_DATA(CLoginDlg)
    enum { IDD = IDD_LOGIN };
    //}}AFX_DATA

    CString m_strNotice;        // shown in red above the buttons (for example after an idle sign-out)
    BOOL    m_bMustChange;      // set when the account must pick a new password

    //{{AFX_VIRTUAL(CLoginDlg)
    protected:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(CLoginDlg)
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()

private:
    void ShowError(LPCTSTR pszText);
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_LOGINDLG_H__INCLUDED_)
