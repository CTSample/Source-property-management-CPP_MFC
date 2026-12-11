// GridView.h : one list-view class serves every table screen (customers, products, stock, users, audit,
// logins, warehouses).  Which table it shows is stored in the document (CMdmsDoc::m_nKind).
//
#if !defined(MDMS_GRIDVIEW_H__INCLUDED_)
#define MDMS_GRIDVIEW_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsBusiness/Services/ClientFacade.h"

class CGridView : public CListView
{
protected:
    CGridView();
    DECLARE_DYNCREATE(CGridView)

public:
    virtual ~CGridView();

    void Reload();                          // asks the facade for the rows and fills the list

    //{{AFX_VIRTUAL(CGridView)
    public:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual void OnInitialUpdate();
    //}}AFX_VIRTUAL

protected:
    void ShowDetail(int nRow);
    void SetStatusText(LPCTSTR pszText);

    //{{AFX_MSG(CGridView)
    afx_msg void OnDblClk(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnKeyDownList(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnViewRefresh();
    afx_msg void OnViewFind();
    afx_msg void OnUpdateViewFind(CCmdUI* pCmdUI);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_GRIDVIEW_H__INCLUDED_)
