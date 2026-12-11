// DashboardView.cpp : implementation of CDashboardView.
//
#include "stdafx.h"
#include "UI/Home/DashboardView.h"
#include "Documents/MdmsDoc.h"
#include "resource.h"
#include "MdmsBusiness/Security/MdmsSession.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TILE_W      200
#define TILE_H      92
#define TILE_GAP    16
#define TILE_LEFT   24
#define TILE_TOP    104
#define TILE_COUNT  7

IMPLEMENT_DYNCREATE(CDashboardView, CView)

BEGIN_MESSAGE_MAP(CDashboardView, CView)
    //{{AFX_MSG_MAP(CDashboardView)
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
    ON_COMMAND(ID_VIEW_REFRESH, &CDashboardView::OnViewRefresh)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

CDashboardView::CDashboardView()
{
    memset(&m_data, 0, sizeof(m_data));
}

CDashboardView::~CDashboardView()
{
}

void CDashboardView::OnInitialUpdate()
{
    CView::OnInitialUpdate();
    GetDocument()->SetTitle(_T("Dashboard"));
    m_fontTitle.CreatePointFont(170, _T("Segoe UI"));
    m_fontNumber.CreatePointFont(200, _T("Segoe UI"));
    m_fontLabel.CreatePointFont(90, _T("Segoe UI"));
    LoadData();
}

void CDashboardView::LoadData()
{
    CWaitCursor wait;

    if (!CClientFacade::Instance()->GetDashboard(m_data, m_strError))
        memset(&m_data, 0, sizeof(m_data));
    Invalidate();
}

BOOL CDashboardView::OnEraseBkgnd(CDC* pDC)
{
    UNREFERENCED_PARAMETER(pDC);
    return TRUE;                    // OnDraw paints the whole client area
}

void CDashboardView::OnSize(UINT nType, int cx, int cy)
{
    CView::OnSize(nType, cx, cy);
    Invalidate();
}

void CDashboardView::OnViewRefresh()
{
    LoadData();
}

void CDashboardView::OnDraw(CDC* pDC)
{
    CMdmsSession* pSession = CMdmsSession::Instance();
    CRect rcClient;
    CFont* pOldFont;
    CString strValue[TILE_COUNT];
    CString strLine;
    LPCTSTR pszLabel[TILE_COUNT] = { _T("Customers"), _T("Products"), _T("Suppliers"), _T("Warehouses"),
                                     _T("Users"), _T("Items below reorder point"), _T("Stock value at average cost") };
    COLORREF crAccent[TILE_COUNT];
    int nColumns;
    int nRows;
    int nTile;
    int x;
    int y;

    GetClientRect(&rcClient);
    pDC->FillSolidRect(&rcClient, RGB(255, 255, 255));
    pDC->SetBkMode(TRANSPARENT);

    // header
    pOldFont = pDC->SelectObject(&m_fontTitle);
    pDC->SetTextColor(RGB(22, 22, 22));
    pDC->TextOut(TILE_LEFT, 18, _T("Dashboard"));
    pDC->SelectObject(&m_fontLabel);
    pDC->SetTextColor(RGB(82, 82, 82));
    strLine = _T("Meridian Distribution Co.   |   signed in as ") + pSession->GetUserName() + _T(" (") + pSession->GetFullName() +
              _T("), roles: ") + pSession->GetRolesText();
    pDC->TextOut(TILE_LEFT, 58, strLine);
    strLine = _T("Database: ") + CClientFacade::Instance()->DescribeDatabase();
    pDC->TextOut(TILE_LEFT, 76, strLine);

    if (!m_strError.IsEmpty())
    {
        pDC->SetTextColor(RGB(218, 30, 40));
        pDC->TextOut(TILE_LEFT, TILE_TOP, m_strError);
        pDC->SelectObject(pOldFont);
        return;
    }

    strValue[0].Format(_T("%ld"), m_data.lCustomers);
    strValue[1].Format(_T("%ld"), m_data.lProducts);
    strValue[2].Format(_T("%ld"), m_data.lSuppliers);
    strValue[3].Format(_T("%ld"), m_data.lWarehouses);
    strValue[4].Format(_T("%ld"), m_data.lUsers);
    strValue[5].Format(_T("%ld"), m_data.lBelowReorder);
    strValue[6] = CMdmsUtil::FormatMoneyDisplay(CMdmsUtil::MoneyFromDouble(m_data.dStockValue));
    for (nTile = 0; nTile < TILE_COUNT; nTile++)
        crAccent[nTile] = RGB(15, 98, 254);
    crAccent[5] = (m_data.lBelowReorder > 0) ? RGB(218, 30, 40) : RGB(36, 161, 72);
    crAccent[6] = RGB(36, 161, 72);

    nColumns = (rcClient.Width() - TILE_LEFT + TILE_GAP) / (TILE_W + TILE_GAP);
    if (nColumns < 1)
        nColumns = 1;
    nRows = (TILE_COUNT + nColumns - 1) / nColumns;

    for (nTile = 0; nTile < TILE_COUNT; nTile++)
    {
        x = TILE_LEFT + (nTile % nColumns) * (TILE_W + TILE_GAP);
        y = TILE_TOP + (nTile / nColumns) * (TILE_H + TILE_GAP);
        pDC->FillSolidRect(x, y, TILE_W, TILE_H, RGB(244, 244, 244));
        pDC->FillSolidRect(x, y, TILE_W, 4, crAccent[nTile]);
        pDC->SelectObject(&m_fontLabel);
        pDC->SetTextColor(RGB(82, 82, 82));
        pDC->TextOut(x + 14, y + 16, pszLabel[nTile]);
        pDC->SelectObject(&m_fontNumber);
        pDC->SetTextColor(RGB(22, 22, 22));
        pDC->TextOut(x + 14, y + 40, strValue[nTile]);
    }

    y = TILE_TOP + nRows * (TILE_H + TILE_GAP) + 12;
    pDC->SelectObject(&m_fontLabel);
    pDC->SetTextColor(RGB(82, 82, 82));
    pDC->TextOut(TILE_LEFT, y, _T("Use the Navigate menu to open customers, products, stock levels, warehouses, users and the audit log."));
    pDC->TextOut(TILE_LEFT, y + 18, _T("In a list: double-click a row for details, Ctrl+F to filter, F5 to reload. Menus follow your permissions."));
    pDC->SelectObject(pOldFont);
}
