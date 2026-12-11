// FindDlg.h : small modal dialog that asks for the text a list should be filtered by.
//
#if !defined(MDMS_FINDDLG_H__INCLUDED_)
#define MDMS_FINDDLG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CFindDlg : public CDialog
{
public:
    CFindDlg(LPCTSTR pszText, CWnd* pParent = NULL);

    //{{AFX_DATA(CFindDlg)
    enum { IDD = IDD_FIND };
    //}}AFX_DATA

    CString m_strText;

    //{{AFX_VIRTUAL(CFindDlg)
    protected:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(CFindDlg)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_FINDDLG_H__INCLUDED_)
