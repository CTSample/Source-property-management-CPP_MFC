// MdmsDoc.h : document of one MDI window.  It holds no data of its own; it only remembers which screen the
// window shows (dashboard or one list) and the text filter of a list.  The data comes from CClientFacade.
//
#if !defined(MDMS_MDMSDOC_H__INCLUDED_)
#define MDMS_MDMSDOC_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMdmsDoc : public CDocument
{
protected:
    CMdmsDoc();
    DECLARE_DYNCREATE(CMdmsDoc)

public:
    virtual ~CMdmsDoc();

    int     m_nKind;            // -1 = dashboard, otherwise an EGridKind value
    CString m_strFilter;        // text typed in Find; empty = show all rows

    //{{AFX_VIRTUAL(CMdmsDoc)
    public:
    virtual BOOL OnNewDocument();
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(CMdmsDoc)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}

#endif // !defined(MDMS_MDMSDOC_H__INCLUDED_)
