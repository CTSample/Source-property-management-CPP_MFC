// ClientFacade.cpp : implementation of CGridData and CClientFacade.
//
#include "stdafx.h"
#include "Services/ClientFacade.h"
#include "Services/AuthService.h"
#include "Security/MdmsSession.h"
#include "Security/PermissionChecker.h"
#include "Rules/CreditPolicy.h"
#include "MdmsData/Connection/DbConnection.h"
#include "MdmsData/Recordsets/DbResult.h"
#include "MdmsData/Dao/CustomerDao.h"
#include "MdmsData/Dao/ProductDao.h"
#include "MdmsData/Dao/ReferenceDao.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsConfig.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Infrastructure/Logger.h"
#include "MdmsCommon/MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGridData

void CGridData::Clear()
{
    m_columns.RemoveAll();
    m_right.RemoveAll();
    m_cells.RemoveAll();
}

void CGridData::AddColumn(LPCTSTR pszTitle, BOOL bRightAlign)
{
    m_columns.Add(pszTitle != NULL ? pszTitle : _T(""));
    m_right.Add((BYTE)(bRightAlign ? 1 : 0));
}

void CGridData::AddCell(LPCTSTR pszText)
{
    m_cells.Add(pszText != NULL ? pszText : _T(""));
}

int CGridData::GetRowCount() const
{
    if (m_columns.GetSize() == 0)
        return 0;
    return m_cells.GetSize() / m_columns.GetSize();
}

CString CGridData::GetColumnTitle(int nCol) const
{
    if (nCol < 0 || nCol >= m_columns.GetSize())
        return CString();
    return m_columns.GetAt(nCol);
}

BOOL CGridData::IsRightAligned(int nCol) const
{
    if (nCol < 0 || nCol >= m_right.GetSize())
        return FALSE;
    return m_right.GetAt(nCol) != 0;
}

CString CGridData::GetCell(int nRow, int nCol) const
{
    int nIndex = nRow * m_columns.GetSize() + nCol;

    if (nCol < 0 || nCol >= m_columns.GetSize() || nIndex < 0 || nIndex >= m_cells.GetSize())
        return CString();
    return m_cells.GetAt(nIndex);
}

/////////////////////////////////////////////////////////////////////////////
// CClientFacade - basics

static CCriticalSection g_csFacade;
static CClientFacade*   g_pFacade = NULL;

CClientFacade::CClientFacade()
{
    m_pConn = NULL;
}

CClientFacade* CClientFacade::Instance()
{
    CSingleLock lock(&g_csFacade, TRUE);

    if (g_pFacade == NULL)
        g_pFacade = new CClientFacade;
    return g_pFacade;
}

CString CClientFacade::ErrorText(CException* pEx)
{
    if (pEx->IsKindOf(RUNTIME_CLASS(CMdmsException)))
        return ((CMdmsException*)pEx)->GetText();
    return CMdmsException::DescribeAny(pEx);
}

LPCTSTR CClientFacade::GridTitle(EGridKind eKind)
{
    switch (eKind)
    {
    case MDMS_GRID_CUSTOMERS:  return _T("Customers");
    case MDMS_GRID_PRODUCTS:   return _T("Product catalogue");
    case MDMS_GRID_STOCK:      return _T("Stock levels");
    case MDMS_GRID_USERS:      return _T("Users and roles");
    case MDMS_GRID_AUDIT:      return _T("Audit log");
    case MDMS_GRID_LOGINS:     return _T("Login history");
    case MDMS_GRID_WAREHOUSES: return _T("Stock by warehouse");
    }
    return _T("");
}

LPCTSTR CClientFacade::GridPermission(EGridKind eKind)
{
    switch (eKind)
    {
    case MDMS_GRID_CUSTOMERS:  return MDMS_PERM_CUST_VIEW;
    case MDMS_GRID_PRODUCTS:   return MDMS_PERM_PROD_VIEW;
    case MDMS_GRID_STOCK:      return MDMS_PERM_STOCK_VIEW;
    case MDMS_GRID_USERS:      return MDMS_PERM_ADMIN_USER;
    case MDMS_GRID_AUDIT:      return MDMS_PERM_AUDIT_VIEW;
    case MDMS_GRID_LOGINS:     return MDMS_PERM_AUDIT_VIEW;
    case MDMS_GRID_WAREHOUSES: return MDMS_PERM_STOCK_VIEW;
    }
    return _T("");
}

BOOL CClientFacade::GridIsSearchable(EGridKind eKind)
{
    return eKind == MDMS_GRID_CUSTOMERS || eKind == MDMS_GRID_PRODUCTS || eKind == MDMS_GRID_STOCK ||
           eKind == MDMS_GRID_AUDIT || eKind == MDMS_GRID_LOGINS;
}

/////////////////////////////////////////////////////////////////////////////
// connection / session

BOOL CClientFacade::Connect(CString& strError)
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();

    Disconnect();
    strError.Empty();
    if (CSqlDialect::ParseProfile(pCfg->GetDbProfile()) == MDMS_PROFILE_JET && !CMdmsUtil::FileExists(pCfg->GetJetPath()))
    {
        strError = _T("The demo database was not found:\n") + pCfg->GetJetPath() +
                   _T("\n\nCreate it with scripts\\create-database.ps1 and start the application again.");
        return FALSE;
    }
    m_pConn = new CDbConnection;
    try
    {
        m_pConn->Open();
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        delete m_pConn;
        m_pConn = NULL;
        CLogger::Instance()->Write(MDMS_LOG_ERROR, _T("Facade"), _T("Connect failed: ") + strError);
        strError += _T("\n\nDatabase: ") + DescribeDatabase();
        return FALSE;
    }
    CLogger::Instance()->Write(MDMS_LOG_INFO, _T("Facade"), _T("Connected: ") + DescribeDatabase());
    return TRUE;
}

void CClientFacade::Disconnect()
{
    if (m_pConn != NULL)
    {
        m_pConn->Close();
        delete m_pConn;
        m_pConn = NULL;
    }
}

CString CClientFacade::DescribeDatabase() const
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();
    CString str;

    if (CSqlDialect::ParseProfile(pCfg->GetDbProfile()) == MDMS_PROFILE_JET)
        str = _T("Jet 4.0: ") + pCfg->GetJetPath();
    else
        str = _T("SQL Server: ") + pCfg->GetSqlServer() + _T(" / ") + pCfg->GetSqlDatabase();
    return str;
}

CString CClientFacade::DescribeDatabaseShort() const
{
    CMdmsConfig* pCfg = CMdmsConfig::Instance();
    CString str;
    CString strFile;
    int nSlash;

    if (CSqlDialect::ParseProfile(pCfg->GetDbProfile()) == MDMS_PROFILE_JET)
    {
        strFile = pCfg->GetJetPath();
        nSlash = strFile.ReverseFind('\\');
        if (nSlash >= 0)
            strFile = strFile.Mid(nSlash + 1);
        str = _T("Jet: ") + strFile;
    }
    else
        str = _T("SQL Server: ") + pCfg->GetSqlDatabase();
    return str;
}

BOOL CClientFacade::Login(LPCTSTR pszUser, LPCTSTR pszPassword, CString& strError, BOOL& bMustChange)
{
    bMustChange = FALSE;
    strError.Empty();
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        CAuthService auth(m_pConn);
        bMustChange = auth.Login(pszUser, pszPassword, CMdmsUtil::GetWorkstationName());
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

void CClientFacade::Logout()
{
    if (m_pConn == NULL)
        return;
    try
    {
        CAuthService auth(m_pConn);
        auth.Logout();
    }
    catch (CException* e)
    {
        CLogger::Instance()->Write(MDMS_LOG_WARN, _T("Facade"), _T("Logout: ") + ErrorText(e));
        e->Delete();
    }
}

BOOL CClientFacade::ChangePassword(LPCTSTR pszOld, LPCTSTR pszNew, CString& strError)
{
    strError.Empty();
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        CAuthService auth(m_pConn);
        auth.ChangePassword(CMdmsSession::Instance()->GetUserName(), pszOld, pszNew);
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

int CClientFacade::GetIdleLimitMinutes()
{
    int nMinutes = MDMS_DEFAULT_IDLE_MINUTES;

    if (m_pConn == NULL)
        return nMinutes;
    try
    {
        CParameterDao params(m_pConn);
        nMinutes = (int)params.GetInt(_T("Session.IdleMinutes"), MDMS_DEFAULT_IDLE_MINUTES);
    }
    catch (CException* e)
    {
        e->Delete();
    }
    return nMinutes;
}

/////////////////////////////////////////////////////////////////////////////
// dashboard

BOOL CClientFacade::GetDashboard(SDashboardData& data, CString& strError)
{
    strError.Empty();
    memset(&data, 0, sizeof(data));
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        data.lCustomers = m_pConn->QueryLong(_T("SELECT COUNT(*) FROM CUSTOMER"), 0);
        data.lProducts = m_pConn->QueryLong(_T("SELECT COUNT(*) FROM PRODUCT"), 0);
        data.lSuppliers = m_pConn->QueryLong(_T("SELECT COUNT(*) FROM SUPPLIER"), 0);
        data.lWarehouses = m_pConn->QueryLong(_T("SELECT COUNT(*) FROM WAREHOUSE"), 0);
        data.lUsers = m_pConn->QueryLong(_T("SELECT COUNT(*) FROM APP_USER"), 0);
        data.dStockValue = m_pConn->QueryDouble(_T("SELECT SUM(s.OnHand * s.AvgCost) FROM STOCK_LEVEL s"), 0.0);
        data.lBelowReorder = m_pConn->QueryLong(
            _T("SELECT COUNT(*) FROM STOCK_LEVEL s, PRODUCT p WHERE s.ProductId = p.ProductId ")
            _T("AND s.OnHand - s.Allocated + s.OnOrder < p.ReorderPoint"), 0);
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// grids

static CString FormatCell(CDbResult& rs, int nCol, TCHAR chType)
{
    CString str;
    double d;

    switch (chType)
    {
    case 'B':
        return rs.GetBool(nCol) ? CString(_T("Yes")) : CString(_T("No"));
    case 'M':
        return CMdmsUtil::FormatMoneyDisplay(rs.GetCurrency(nCol));
    case 'N':
        d = rs.GetDouble(nCol);
        str.Format(_T("%.3f"), d);
        while (str.GetLength() > 1 && str[str.GetLength() - 1] == '0')
            str = str.Left(str.GetLength() - 1);
        if (str.GetLength() > 0 && str[str.GetLength() - 1] == '.')
            str = str.Left(str.GetLength() - 1);
        return str;
    case 'D':
        str = rs.GetString(nCol);
        if (str.GetLength() > 16)
            str = str.Left(16);
        return str;
    }
    return rs.GetString(nCol);
}

BOOL CClientFacade::RunGrid(LPCTSTR pszSql, LPCTSTR pszHeaders, LPCTSTR pszFormat, CGridData& grid)
{
    CStringArray heads;
    CDbResult rs(m_pConn);
    CString strFormat(pszFormat);
    int nCols = strFormat.GetLength();
    int i;

    CMdmsUtil::Split(pszHeaders, '|', heads);
    for (i = 0; i < nCols; i++)
    {
        CString strTitle;
        if (i < heads.GetSize())
            strTitle = heads.GetAt(i);
        grid.AddColumn(strTitle, strFormat[i] == 'M' || strFormat[i] == 'N');
    }
    rs.Open(pszSql);
    while (!rs.IsEof())
    {
        for (i = 0; i < nCols; i++)
            grid.AddCell(FormatCell(rs, i, strFormat[i]));
        rs.MoveNext();
    }
    return TRUE;
}

BOOL CClientFacade::LoadGrid(EGridKind eKind, LPCTSTR pszFilter, CGridData& grid, CString& strError)
{
    CString strSql;
    CString strWhere;
    CString strFilter = CMdmsUtil::Trim(pszFilter);

    strError.Empty();
    grid.Clear();
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        const CSqlDialect& d = m_pConn->Dialect();

        CPermissionChecker::Require(GridPermission(eKind));
        switch (eKind)
        {
        case MDMS_GRID_CUSTOMERS:
            if (!strFilter.IsEmpty())
                strWhere.Format(_T(" AND (c.Name LIKE %s OR c.CustomerCode LIKE %s OR c.BillCity LIKE %s)"),
                                (LPCTSTR)d.LikeContains(strFilter), (LPCTSTR)d.LikePrefix(strFilter), (LPCTSTR)d.LikePrefix(strFilter));
            strSql.Format(_T("SELECT %sc.CustomerCode, c.Name, g.Name, c.Status, c.BillCity, c.BillRegion, c.Phone, c.Salesperson, ")
                          _T("c.CreditLimit FROM CUSTOMER c, CUSTOMER_GROUP g WHERE c.GroupId = g.GroupId%s ORDER BY c.Name"),
                          (LPCTSTR)d.TopClause(500), (LPCTSTR)strWhere);
            RunGrid(strSql, _T("Code|Name|Group|Status|City|Region|Phone|Salesperson|Credit limit"), _T("SSSSSSSSM"), grid);
            break;
        case MDMS_GRID_PRODUCTS:
            if (!strFilter.IsEmpty())
                strWhere.Format(_T(" AND (p.Sku LIKE %s OR p.Description LIKE %s OR p.Barcode = %s)"),
                                (LPCTSTR)d.LikePrefix(strFilter), (LPCTSTR)d.LikeContains(strFilter), (LPCTSTR)CMdmsUtil::QuoteSql(strFilter));
            strSql.Format(_T("SELECT %sp.Sku, p.Description, cat.Name, u.Code, p.Status, p.ListPrice, p.StdCost, ")
                          _T("(SELECT SUM(s.OnHand) FROM STOCK_LEVEL s WHERE s.ProductId = p.ProductId) ")
                          _T("FROM PRODUCT p, PRODUCT_CATEGORY cat, UNIT_OF_MEASURE u ")
                          _T("WHERE p.CategoryId = cat.CategoryId AND p.BaseUomId = u.UomId%s ORDER BY p.Sku"),
                          (LPCTSTR)d.TopClause(500), (LPCTSTR)strWhere);
            RunGrid(strSql, _T("SKU|Description|Category|UoM|Status|List price|Std cost|On hand (all warehouses)"), _T("SSSSSMMN"), grid);
            break;
        case MDMS_GRID_STOCK:
            if (!strFilter.IsEmpty())
                strWhere.Format(_T(" AND (p.Sku LIKE %s OR p.Description LIKE %s OR w.Code LIKE %s)"),
                                (LPCTSTR)d.LikePrefix(strFilter), (LPCTSTR)d.LikeContains(strFilter), (LPCTSTR)d.LikePrefix(strFilter));
            strSql.Format(_T("SELECT %sw.Code, p.Sku, p.Description, s.OnHand, s.Allocated, s.OnHand - s.Allocated, s.OnOrder, ")
                          _T("p.ReorderPoint, s.AvgCost FROM STOCK_LEVEL s, PRODUCT p, WAREHOUSE w ")
                          _T("WHERE s.ProductId = p.ProductId AND s.WarehouseId = w.WarehouseId%s ORDER BY w.Code, p.Sku"),
                          (LPCTSTR)d.TopClause(1000), (LPCTSTR)strWhere);
            RunGrid(strSql, _T("Warehouse|SKU|Description|On hand|Allocated|Available|On order|Reorder point|Avg cost"), _T("SSSNNNNNM"), grid);
            break;
        case MDMS_GRID_USERS:
            RunGrid(_T("SELECT u.UserName, u.FullName, r.RoleCode, u.IsActive, u.IsLocked, u.FailedLogins, u.LastLogin ")
                    _T("FROM APP_USER u, USER_ROLE ur, APP_ROLE r WHERE u.UserId = ur.UserId AND ur.RoleId = r.RoleId ")
                    _T("ORDER BY u.UserName"),
                    _T("User|Full name|Role|Active|Locked|Failed logins|Last login"), _T("SSSBBND"), grid);
            break;
        case MDMS_GRID_AUDIT:
            if (!strFilter.IsEmpty())
                strWhere.Format(_T(" WHERE a.UserName LIKE %s OR a.EventType LIKE %s OR a.EntityKey LIKE %s"),
                                (LPCTSTR)d.LikePrefix(strFilter), (LPCTSTR)d.LikePrefix(strFilter), (LPCTSTR)d.LikePrefix(strFilter));
            strSql.Format(_T("SELECT %sa.EventAt, a.UserName, a.EventType, a.EntityType, a.EntityKey, a.Description, a.Outcome ")
                          _T("FROM AUDIT_LOG a%s ORDER BY a.AuditId DESC"), (LPCTSTR)d.TopClause(500), (LPCTSTR)strWhere);
            RunGrid(strSql, _T("When|User|Event|Entity|Key|Description|Outcome"), _T("DSSSSSS"), grid);
            break;
        case MDMS_GRID_LOGINS:
            if (!strFilter.IsEmpty())
                strWhere.Format(_T(" WHERE h.UserName LIKE %s OR h.Workstation LIKE %s"), (LPCTSTR)d.LikePrefix(strFilter),
                                (LPCTSTR)d.LikePrefix(strFilter));
            strSql.Format(_T("SELECT %sh.AttemptedAt, h.UserName, h.Success, h.Workstation FROM LOGIN_HISTORY h%s ORDER BY h.LoginId DESC"),
                          (LPCTSTR)d.TopClause(500), (LPCTSTR)strWhere);
            RunGrid(strSql, _T("When|User|Succeeded|Workstation"), _T("DSBS"), grid);
            break;
        case MDMS_GRID_WAREHOUSES:
            RunGrid(_T("SELECT w.Code, w.Name, COUNT(*), SUM(s.OnHand), SUM(s.OnHand * s.AvgCost) FROM STOCK_LEVEL s, WAREHOUSE w ")
                    _T("WHERE s.WarehouseId = w.WarehouseId GROUP BY w.Code, w.Name ORDER BY w.Code"),
                    _T("Warehouse|Name|Products stocked|Units on hand|Stock value"), _T("SSNNM"), grid);
            break;
        default:
            break;
        }
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        grid.Clear();
        return FALSE;
    }
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// detail texts

BOOL CClientFacade::GetCustomerDetail(LPCTSTR pszCode, CString& strText, CString& strError)
{
    strText.Empty();
    strError.Empty();
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        CCustomerDao dao(m_pConn);
        CParameterDao params(m_pConn);
        CCustomerEntity c;
        SCreditInput in;
        CString strGroup;
        CString strTerms;
        CString strLine;
        COleCurrency curAvailable;
        ECreditDecision eDecision;
        long lTolerance;

        CPermissionChecker::Require(MDMS_PERM_CUST_VIEW);
        if (!dao.FindByCode(pszCode, c))
        {
            strError = _T("Customer not found.");
            return FALSE;
        }
        strLine.Format(_T("SELECT g.Name FROM CUSTOMER_GROUP g WHERE g.GroupId = %ld"), c.lGroupId);
        strGroup = m_pConn->QueryString(strLine, _T(""));
        strLine.Format(_T("SELECT t.Code FROM PAYMENT_TERMS t WHERE t.TermsId = %ld"), c.lTermsId);
        strTerms = m_pConn->QueryString(strLine, _T(""));
        lTolerance = params.GetInt(_T("Credit.OverdueTolerance"), 10);

        in.strCustomerStatus = c.strStatus;
        in.curCreditLimit = c.curCreditLimit;
        in.curOpenInvoices = dao.GetOpenInvoiceBalance(c.lCustomerId);
        in.curOpenOrders = dao.GetOpenOrderValue(c.lCustomerId, 0);
        in.curNewOrderTotal = COleCurrency(0, 0);
        in.lOverdueDays = dao.GetOverdueDays(c.lCustomerId, CMdmsUtil::Today());
        in.lOverdueTolerance = lTolerance;
        in.bCashTerms = (strTerms == _T("COD"));
        eDecision = CCreditPolicy::Evaluate(in);
        curAvailable = CCreditPolicy::Available(in);

        strText += _T("CUSTOMER ") + c.strCode + _T("\r\n");
        strText += _T("------------------------------------------------\r\n");
        strText += _T("Name            : ") + c.strName + _T("\r\n");
        strText += _T("Group           : ") + strGroup + _T("\r\n");
        strText += _T("Status          : ") + c.strStatus;
        if (!c.strHoldReason.IsEmpty())
            strText += _T("  (") + c.strHoldReason + _T(")");
        strText += _T("\r\n");
        strText += _T("Address         : ") + c.strBillAddr1 + _T(", ") + c.strBillCity + _T(" ") + c.strBillRegion + _T(" ") +
                   c.strBillPostal + _T(" ") + c.strBillCountry + _T("\r\n");
        strText += _T("Phone / e-mail  : ") + c.strPhone + _T("  /  ") + c.strEmail + _T("\r\n");
        strText += _T("Salesperson     : ") + c.strSalesperson + _T("\r\n");
        strText += _T("Payment terms   : ") + strTerms + _T("\r\n");
        strText += _T("Tax exempt      : ") + CString(c.bTaxExempt ? _T("Yes (cert ") + c.strTaxCertNo + _T(")") : _T("No")) + _T("\r\n");
        strText += _T("\r\nCREDIT\r\n");
        strText += _T("------------------------------------------------\r\n");
        strText += _T("Credit limit    : ") + CMdmsUtil::FormatMoneyDisplay(c.curCreditLimit) + _T("\r\n");
        strText += _T("Open invoices   : ") + CMdmsUtil::FormatMoneyDisplay(in.curOpenInvoices) + _T("\r\n");
        strText += _T("Open orders     : ") + CMdmsUtil::FormatMoneyDisplay(in.curOpenOrders) + _T("\r\n");
        strText += _T("Credit available: ") + CMdmsUtil::FormatMoneyDisplay(curAvailable) + _T("\r\n");
        strLine.Format(_T("Days overdue    : %ld (tolerance %ld)\r\n"), in.lOverdueDays, lTolerance);
        strText += strLine;
        strText += _T("Credit decision : ") + CCreditPolicy::DescribeDecision(eDecision) + _T("\r\n");
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

BOOL CClientFacade::GetProductDetail(LPCTSTR pszSku, CString& strText, CString& strError)
{
    strText.Empty();
    strError.Empty();
    if (m_pConn == NULL)
    {
        strError = _T("Not connected to the database.");
        return FALSE;
    }
    try
    {
        CProductDao dao(m_pConn);
        CProductEntity p;
        CDbResult rs(m_pConn);
        CString strSql;
        CString strLine;
        CString strCategory;
        CString strUom;
        double dTotal = 0.0;
        double dMargin = 0.0;

        CPermissionChecker::Require(MDMS_PERM_PROD_VIEW);
        if (!dao.FindBySku(pszSku, p))
        {
            strError = _T("Product not found.");
            return FALSE;
        }
        strSql.Format(_T("SELECT c.Name FROM PRODUCT_CATEGORY c WHERE c.CategoryId = %ld"), p.lCategoryId);
        strCategory = m_pConn->QueryString(strSql, _T(""));
        strSql.Format(_T("SELECT u.Code FROM UNIT_OF_MEASURE u WHERE u.UomId = %ld"), p.lBaseUomId);
        strUom = m_pConn->QueryString(strSql, _T(""));
        if (p.curListPrice > COleCurrency(0, 0))
            dMargin = (CMdmsUtil::MoneyToDouble(p.curListPrice) - CMdmsUtil::MoneyToDouble(p.curStdCost)) /
                      CMdmsUtil::MoneyToDouble(p.curListPrice) * 100.0;

        strText += _T("PRODUCT ") + p.strSku + _T("\r\n");
        strText += _T("------------------------------------------------\r\n");
        strText += _T("Description  : ") + p.strDescription + _T("\r\n");
        strText += _T("Category     : ") + strCategory + _T("\r\n");
        strText += _T("Status       : ") + p.strStatus + _T("\r\n");
        strText += _T("Base unit    : ") + strUom + _T("\r\n");
        strText += _T("Barcode      : ") + p.strBarcode + CString(CMdmsUtil::IsValidEan13(p.strBarcode) ? _T("  (EAN-13 check digit OK)") : _T("  (check digit not valid)")) + _T("\r\n");
        strText += _T("List price   : ") + CMdmsUtil::FormatMoneyDisplay(p.curListPrice) + _T("\r\n");
        strText += _T("Standard cost: ") + CMdmsUtil::FormatMoneyDisplay(p.curStdCost) + _T("\r\n");
        strLine.Format(_T("Margin       : %.1f %%\r\n"), dMargin);
        strText += strLine;
        strLine.Format(_T("Tax rate     : %.2f %%\r\n"), dao.GetTaxRate(p.lProductId) * 100.0);
        strText += strLine;
        strLine.Format(_T("Reorder point: %.0f   Reorder quantity: %.0f\r\n"), p.dReorderPoint, p.dReorderQty);
        strText += strLine;
        strText += _T("\r\nSTOCK BY WAREHOUSE\r\n");
        strText += _T("------------------------------------------------\r\n");
        strSql.Format(_T("SELECT w.Code, s.OnHand, s.Allocated, s.OnOrder FROM STOCK_LEVEL s, WAREHOUSE w ")
                      _T("WHERE s.WarehouseId = w.WarehouseId AND s.ProductId = %ld ORDER BY w.Code"), p.lProductId);
        rs.Open(strSql);
        while (!rs.IsEof())
        {
            strLine.Format(_T("%-6s on hand %8.0f   allocated %8.0f   on order %8.0f\r\n"), (LPCTSTR)rs.GetString(0),
                           rs.GetDouble(1), rs.GetDouble(2), rs.GetDouble(3));
            strText += strLine;
            dTotal += rs.GetDouble(1);
            rs.MoveNext();
        }
        strLine.Format(_T("Total on hand: %.0f\r\n"), dTotal);
        strText += strLine;
    }
    catch (CException* e)
    {
        strError = ErrorText(e);
        e->Delete();
        return FALSE;
    }
    return TRUE;
}
