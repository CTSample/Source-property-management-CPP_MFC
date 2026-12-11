// DashboardView.h : the home screen.  Draws key figures from the live database as tiles.
//
#if !defined(MDMS_DASHBOARDVIEW_H__INCLUDED_)
#define MDMS_DASHBOARDVIEW_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsBusiness/Services/ClientFacade.h"

class CDashboardView : public CView
{
protected:
    CDashboardView();
    DECLARE_DYNCREATE(CDashboardView)

public:
    virtual ~CDashboardView();

    void LoadData();

    //{{AFX_VIRTUAL(CDashboardView)
    public:
    virtual void OnDraw(CDC* pDC);
    virtual void OnInitialUpdate();
    //}}AFX_VIRTUAL

protected:
    SDashboardData m_data;
    CString        m_strError;
    CFont          m_fontTitle;
    CFont          m_fontNumber;
    CFont          m_fontLabel;

    //{{AFX_MSG(CDashboardView)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnViewRefresh();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_DASHBOARDVIEW_H__INCLUDED_)
