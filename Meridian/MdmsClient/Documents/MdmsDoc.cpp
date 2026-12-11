// MdmsDoc.cpp : implementation of CMdmsDoc.
//
#include "stdafx.h"
#include "Documents/MdmsDoc.h"
#include "MdmsClient.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CMdmsDoc, CDocument)

BEGIN_MESSAGE_MAP(CMdmsDoc, CDocument)
    //{{AFX_MSG_MAP(CMdmsDoc)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMdmsDoc::CMdmsDoc()
{
    m_nKind = -1;
}

CMdmsDoc::~CMdmsDoc()
{
}

BOOL CMdmsDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;
    m_nKind = ((CMdmsClientApp*)AfxGetApp())->m_nPendingKind;     // screen requested by CMdmsClientApp::OpenScreen
    m_strFilter.Empty();
    return TRUE;
}
