// DetailDlg.h : modal dialog that shows a block of text (customer or product detail) in a fixed-pitch font.
//
#if !defined(MDMS_DETAILDLG_H__INCLUDED_)
#define MDMS_DETAILDLG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

class CDetailDlg : public CDialog
{
public:
    CDetailDlg(LPCTSTR pszTitle, LPCTSTR pszText, CWnd* pParent = NULL);

    //{{AFX_DATA(CDetailDlg)
    enum { IDD = IDD_DETAIL };
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CDetailDlg)
    protected:
    virtual BOOL OnInitDialog();
    //}}AFX_VIRTUAL

protected:
    CString m_strTitle;
    CString m_strText;
    CFont   m_font;

    //{{AFX_MSG(CDetailDlg)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_DETAILDLG_H__INCLUDED_)
