// ChangePwdDlg.h : modal dialog to change the password of the signed-in user.
//
#if !defined(MDMS_CHANGEPWDDLG_H__INCLUDED_)
#define MDMS_CHANGEPWDDLG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CChangePwdDlg : public CDialog
{
public:
    CChangePwdDlg(CWnd* pParent = NULL);

    //{{AFX_DATA(CChangePwdDlg)
    enum { IDD = IDD_CHANGEPWD };
    //}}AFX_DATA

    BOOL m_bForced;             // TRUE when the account must change the password before it can be used

    //{{AFX_VIRTUAL(CChangePwdDlg)
    protected:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(CChangePwdDlg)
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_CHANGEPWDDLG_H__INCLUDED_)
