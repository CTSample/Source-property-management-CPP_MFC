// GridView.cpp : implementation of CGridView.
//
#include "stdafx.h"
#include "UI/Common/GridView.h"
#include "UI/Common/DetailDlg.h"
#include "UI/Common/FindDlg.h"
#include "Documents/MdmsDoc.h"
#include "resource.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CGridView, CListView)

BEGIN_MESSAGE_MAP(CGridView, CListView)
    //{{AFX_MSG_MAP(CGridView)
    ON_NOTIFY_REFLECT(NM_DBLCLK, &CGridView::OnDblClk)
    ON_NOTIFY_REFLECT(LVN_KEYDOWN, &CGridView::OnKeyDownList)
    ON_COMMAND(ID_VIEW_REFRESH, &CGridView::OnViewRefresh)
    ON_COMMAND(ID_VIEW_FIND, &CGridView::OnViewFind)
    ON_UPDATE_COMMAND_UI(ID_VIEW_FIND, &CGridView::OnUpdateViewFind)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

CGridView::CGridView()
{
}

CGridView::~CGridView()
{
}

BOOL CGridView::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.style |= LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL;
    return CListView::PreCreateWindow(cs);
}

void CGridView::OnInitialUpdate()
{
    CListView::OnInitialUpdate();
    GetListCtrl().SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    Reload();
}

void CGridView::SetStatusText(LPCTSTR pszText)
{
    CFrameWnd* pMain = (CFrameWnd*)AfxGetMainWnd();

    if (pMain != NULL)
        pMain->SetMessageText(pszText);
}

void CGridView::Reload()
{
    CMdmsDoc* pDoc = (CMdmsDoc*)GetDocument();
    CClientFacade* pFacade = CClientFacade::Instance();
    CListCtrl& list = GetListCtrl();
    CGridData grid;
    CString strError;
    CString strTitle;
    CString strStatus;
    EGridKind eKind = (EGridKind)pDoc->m_nKind;
    BOOL bOk;
    int nCols;
    int nRows;
    int nCol;
    int nRow;
    int nItem;
    int nWidth;

    {
        CWaitCursor wait;

        list.SetRedraw(FALSE);
        list.DeleteAllItems();
        while (list.DeleteColumn(0))
            ;
        bOk = pFacade->LoadGrid(eKind, pDoc->m_strFilter, grid, strError);
        if (bOk)
        {
            nCols = grid.GetColumnCount();
            nRows = grid.GetRowCount();
            for (nCol = 0; nCol < nCols; nCol++)
                list.InsertColumn(nCol, grid.GetColumnTitle(nCol), grid.IsRightAligned(nCol) ? LVCFMT_RIGHT : LVCFMT_LEFT, 100);
            for (nRow = 0; nRow < nRows; nRow++)
            {
                nItem = list.InsertItem(nRow, grid.GetCell(nRow, 0));
                for (nCol = 1; nCol < nCols; nCol++)
                    list.SetItemText(nItem, nCol, grid.GetCell(nRow, nCol));
            }
            for (nCol = 0; nCol < nCols; nCol++)
            {
                list.SetColumnWidth(nCol, LVSCW_AUTOSIZE);
                nWidth = list.GetColumnWidth(nCol);
                list.SetColumnWidth(nCol, LVSCW_AUTOSIZE_USEHEADER);
                if (list.GetColumnWidth(nCol) < nWidth)
                    list.SetColumnWidth(nCol, nWidth);
            }
        }
        list.SetRedraw(TRUE);
    }

    strTitle = CClientFacade::GridTitle(eKind);
    if (!pDoc->m_strFilter.IsEmpty())
        strTitle += _T(" - ") + pDoc->m_strFilter;
    pDoc->SetTitle(strTitle);

    if (!bOk)
    {
        SetStatusText(strError);
        AfxMessageBox(strError, MB_ICONEXCLAMATION);
        return;
    }
    strStatus.Format(_T("%s: %d rows%s"), CClientFacade::GridTitle(eKind), grid.GetRowCount(),
                     pDoc->m_strFilter.IsEmpty() ? _T("") : _T(" (filtered)"));
    SetStatusText(strStatus);
}

void CGridView::ShowDetail(int nRow)
{
    CMdmsDoc* pDoc = (CMdmsDoc*)GetDocument();
    CClientFacade* pFacade = CClientFacade::Instance();
    CListCtrl& list = GetListCtrl();
    CString strText;
    CString strError;
    CString strKey;
    CString strTitle;
    BOOL bOk = FALSE;

    switch (pDoc->m_nKind)
    {
    case MDMS_GRID_CUSTOMERS:
        strKey = list.GetItemText(nRow, 0);
        strTitle = _T("Customer ") + strKey;
        bOk = pFacade->GetCustomerDetail(strKey, strText, strError);
        break;
    case MDMS_GRID_PRODUCTS:
        strKey = list.GetItemText(nRow, 0);
        strTitle = _T("Product ") + strKey;
        bOk = pFacade->GetProductDetail(strKey, strText, strError);
        break;
    case MDMS_GRID_STOCK:
        strKey = list.GetItemText(nRow, 1);
        strTitle = _T("Product ") + strKey;
        bOk = pFacade->GetProductDetail(strKey, strText, strError);
        break;
    default:
        return;
    }
    if (!bOk)
    {
        AfxMessageBox(strError, MB_ICONEXCLAMATION);
        return;
    }
    CDetailDlg dlg(strTitle, strText, this);
    dlg.DoModal();
}

void CGridView::OnDblClk(NMHDR* pNMHDR, LRESULT* pResult)
{
    int nSel = GetListCtrl().GetNextItem(-1, LVNI_SELECTED);

    UNREFERENCED_PARAMETER(pNMHDR);
    *pResult = 0;
    if (nSel >= 0)
        ShowDetail(nSel);
}

void CGridView::OnKeyDownList(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLVKEYDOWN* pKey = (NMLVKEYDOWN*)pNMHDR;
    int nSel = GetListCtrl().GetNextItem(-1, LVNI_SELECTED);

    *pResult = 0;
    if (pKey->wVKey == VK_RETURN && nSel >= 0)
        ShowDetail(nSel);
}

void CGridView::OnViewRefresh()
{
    Reload();
}

void CGridView::OnViewFind()
{
    CMdmsDoc* pDoc = (CMdmsDoc*)GetDocument();
    CFindDlg dlg(pDoc->m_strFilter, this);

    if (dlg.DoModal() != IDOK)
        return;
    pDoc->m_strFilter = dlg.m_strText;
    Reload();
}

void CGridView::OnUpdateViewFind(CCmdUI* pCmdUI)
{
    CMdmsDoc* pDoc = (CMdmsDoc*)GetDocument();

    pCmdUI->Enable(CClientFacade::GridIsSearchable((EGridKind)pDoc->m_nKind));
}
