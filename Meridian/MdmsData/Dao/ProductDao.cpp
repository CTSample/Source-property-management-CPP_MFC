// ProductDao.cpp : implementation of CProductDao and CStockDao.
//
#include "stdafx.h"
#include "Dao/ProductDao.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Exceptions/MdmsException.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const TCHAR* const CProductDao::SELECT_PRODUCT =
    _T("SELECT ProductId, Sku, Description, CategoryId, Status, BaseUomId, Weight, Barcode, StdCost, LastCost, ListPrice, ")
    _T("TaxCodeId, ReorderPoint, ReorderQty, PreferredSupplierId FROM PRODUCT ");

void CProductDao::FillProduct(CDbResult& rs, CProductEntity& p)
{
    p.Reset();
    p.lProductId = rs.GetLong(0);
    p.strSku = rs.GetString(1);
    p.strDescription = rs.GetString(2);
    p.lCategoryId = rs.GetLong(3);
    p.strStatus = rs.GetString(4);
    p.lBaseUomId = rs.GetLong(5);
    p.dWeight = rs.GetDouble(6);
    p.strBarcode = rs.GetString(7);
    p.curStdCost = rs.GetCurrency(8);
    p.curLastCost = rs.GetCurrency(9);
    p.curListPrice = rs.GetCurrency(10);
    p.lTaxCodeId = rs.GetLong(11);
    p.dReorderPoint = rs.GetDouble(12);
    p.dReorderQty = rs.GetDouble(13);
    p.lPreferredSupplierId = rs.GetLong(14);
}

BOOL CProductDao::FindById(long lProductId, CProductEntity& prod)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE ProductId = %ld"), SELECT_PRODUCT, lProductId);
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillProduct(rs, prod);
    return TRUE;
}

BOOL CProductDao::FindBySku(LPCTSTR pszSku, CProductEntity& prod)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE Sku = %s"), SELECT_PRODUCT, (LPCTSTR)CMdmsUtil::QuoteSql(pszSku));
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillProduct(rs, prod);
    return TRUE;
}

BOOL CProductDao::SkuExists(LPCTSTR pszSku, long lExceptId)
{
    CString strSql;

    strSql.Format(_T("SELECT ProductId FROM PRODUCT WHERE Sku = %s AND ProductId <> %ld"), (LPCTSTR)CMdmsUtil::QuoteSql(pszSku), lExceptId);
    return m_pConn->Exists(strSql);
}

long CProductDao::Insert(const CProductEntity& p, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("INSERT INTO PRODUCT (Sku, Description, CategoryId, Status, BaseUomId, Weight, Barcode, StdCost, LastCost, ")
                  _T("ListPrice, TaxCodeId, ReorderPoint, ReorderQty, PreferredSupplierId, CreatedAt, CreatedBy, UpdatedAt, UpdatedBy) ")
                  _T("VALUES (%s, %s, %ld, %s, %ld, %s, %s, %s, %s, %s, %ld, %s, %s, %s, %s)"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(p.strSku), (LPCTSTR)CMdmsUtil::QuoteSql(p.strDescription), p.lCategoryId,
                  (LPCTSTR)CMdmsUtil::QuoteSql(p.strStatus), p.lBaseUomId, (LPCTSTR)D().NumberLiteral(p.dWeight, 3),
                  (LPCTSTR)D().NullOrString(p.strBarcode), (LPCTSTR)D().MoneyLiteral(p.curStdCost),
                  (LPCTSTR)D().MoneyLiteral(p.curLastCost), (LPCTSTR)D().MoneyLiteral(p.curListPrice), p.lTaxCodeId,
                  (LPCTSTR)D().NumberLiteral(p.dReorderPoint, 3), (LPCTSTR)D().NumberLiteral(p.dReorderQty, 3),
                  (LPCTSTR)D().NullOrLong(p.lPreferredSupplierId), (LPCTSTR)AuditInsertValues(pszActor));
    return m_pConn->InsertGetId(strSql);
}

void CProductDao::Update(const CProductEntity& p, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("UPDATE PRODUCT SET Description = %s, CategoryId = %ld, Status = %s, BaseUomId = %ld, Weight = %s, ")
                  _T("Barcode = %s, StdCost = %s, LastCost = %s, ListPrice = %s, TaxCodeId = %ld, ReorderPoint = %s, ")
                  _T("ReorderQty = %s, PreferredSupplierId = %s, %s WHERE ProductId = %ld"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(p.strDescription), p.lCategoryId, (LPCTSTR)CMdmsUtil::QuoteSql(p.strStatus),
                  p.lBaseUomId, (LPCTSTR)D().NumberLiteral(p.dWeight, 3), (LPCTSTR)D().NullOrString(p.strBarcode),
                  (LPCTSTR)D().MoneyLiteral(p.curStdCost), (LPCTSTR)D().MoneyLiteral(p.curLastCost),
                  (LPCTSTR)D().MoneyLiteral(p.curListPrice), p.lTaxCodeId, (LPCTSTR)D().NumberLiteral(p.dReorderPoint, 3),
                  (LPCTSTR)D().NumberLiteral(p.dReorderQty, 3), (LPCTSTR)D().NullOrLong(p.lPreferredSupplierId),
                  (LPCTSTR)AuditUpdateSet(pszActor), p.lProductId);
    m_pConn->Execute(strSql);
}

int CProductDao::Search(LPCTSTR pszText, int nMaxRows, CTypedPtrArray<CPtrArray, CProductEntity*>& results)
{
    CDbResult rs(m_pConn);
    CString strSql;
    CString strWhere;

    if (!CMdmsUtil::IsBlank(pszText))
        strWhere.Format(_T("WHERE Sku LIKE %s OR Description LIKE %s OR Barcode = %s "), (LPCTSTR)D().LikePrefix(pszText),
                        (LPCTSTR)D().LikeContains(pszText), (LPCTSTR)CMdmsUtil::QuoteSql(pszText));
    strSql.Format(_T("SELECT %sProductId, Sku, Description, CategoryId, Status, BaseUomId, Weight, Barcode, StdCost, LastCost, ")
                  _T("ListPrice, TaxCodeId, ReorderPoint, ReorderQty, PreferredSupplierId FROM PRODUCT %sORDER BY Sku"),
                  (LPCTSTR)D().TopClause(nMaxRows), (LPCTSTR)strWhere);
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        CProductEntity* pProd = new CProductEntity;
        FillProduct(rs, *pProd);
        results.Add(pProd);
        rs.MoveNext();
    }
    return results.GetSize();
}

int CProductDao::CountAll()
{
    return (int)m_pConn->QueryLong(_T("SELECT COUNT(*) FROM PRODUCT"), 0);
}

double CProductDao::GetConversionFactor(long lProductId, long lUomId)
{
    CString strSql;

    strSql.Format(_T("SELECT ConversionFactor FROM PRODUCT_UOM WHERE ProductId = %ld AND UomId = %ld"), lProductId, lUomId);
    return m_pConn->QueryDouble(strSql, 1.0);
}

double CProductDao::GetTaxRate(long lProductId)
{
    CString strSql;

    strSql.Format(_T("SELECT T.Rate FROM TAX_CODE T, PRODUCT P WHERE P.TaxCodeId = T.TaxCodeId AND P.ProductId = %ld"), lProductId);
    return m_pConn->QueryDouble(strSql, 0.0);
}

/////////////////////////////////////////////////////////////////////////////
// CStockDao

double CStockDao::GetOnHand(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT OnHand FROM STOCK_LEVEL WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return m_pConn->QueryDouble(strSql, 0.0);
}

double CStockDao::GetAllocated(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT Allocated FROM STOCK_LEVEL WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return m_pConn->QueryDouble(strSql, 0.0);
}

double CStockDao::GetAvailable(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT OnHand - Allocated FROM STOCK_LEVEL WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return m_pConn->QueryDouble(strSql, 0.0);
}

COleCurrency CStockDao::GetAvgCost(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT AvgCost FROM STOCK_LEVEL WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return CMdmsUtil::MoneyFromDouble(m_pConn->QueryDouble(strSql, 0.0));
}

BOOL CStockDao::HasLevel(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT StockLevelId FROM STOCK_LEVEL WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return m_pConn->Exists(strSql);
}

void CStockDao::ApplyDelta(long lProductId, long lWarehouseId, double dOnHandDelta, double dAllocatedDelta, double dOnOrderDelta)
{
    CString strSql;

    if (!HasLevel(lProductId, lWarehouseId))
    {
        strSql.Format(_T("INSERT INTO STOCK_LEVEL (ProductId, WarehouseId, OnHand, Allocated, OnOrder, InTransit, AvgCost, UpdatedAt) ")
                      _T("VALUES (%ld, %ld, 0, 0, 0, 0, 0, %s)"), lProductId, lWarehouseId, (LPCTSTR)D().NowExpr());
        m_pConn->Execute(strSql);
    }
    strSql.Format(_T("UPDATE STOCK_LEVEL SET OnHand = OnHand + (%s), Allocated = Allocated + (%s), OnOrder = OnOrder + (%s), ")
                  _T("UpdatedAt = %s WHERE ProductId = %ld AND WarehouseId = %ld"),
                  (LPCTSTR)D().NumberLiteral(dOnHandDelta, 3), (LPCTSTR)D().NumberLiteral(dAllocatedDelta, 3),
                  (LPCTSTR)D().NumberLiteral(dOnOrderDelta, 3), (LPCTSTR)D().NowExpr(), lProductId, lWarehouseId);
    m_pConn->Execute(strSql);
}

void CStockDao::SetAvgCost(long lProductId, long lWarehouseId, const COleCurrency& cur)
{
    CString strSql;

    strSql.Format(_T("UPDATE STOCK_LEVEL SET AvgCost = %s WHERE ProductId = %ld AND WarehouseId = %ld"),
                  (LPCTSTR)D().MoneyLiteral(cur), lProductId, lWarehouseId);
    m_pConn->Execute(strSql);
}

void CStockDao::AddMovement(long lProductId, long lWarehouseId, LPCTSTR pszType, double dQty, const COleCurrency& curUnitCost,
                            LPCTSTR pszRefType, long lRefId, long lReasonId, LPCTSTR pszUser)
{
    CString strSql;

    strSql.Format(_T("INSERT INTO STOCK_MOVEMENT (ProductId, WarehouseId, MovementType, Qty, UnitCost, RefType, RefId, ReasonId, ")
                  _T("PostedAt, PostedBy) VALUES (%ld, %ld, %s, %s, %s, %s, %s, %s, %s, %s)"),
                  lProductId, lWarehouseId, (LPCTSTR)CMdmsUtil::QuoteSql(pszType), (LPCTSTR)D().NumberLiteral(dQty, 3),
                  (LPCTSTR)D().MoneyLiteral(curUnitCost), (LPCTSTR)D().NullOrString(pszRefType), (LPCTSTR)D().NullOrLong(lRefId),
                  (LPCTSTR)D().NullOrLong(lReasonId), (LPCTSTR)D().NowExpr(),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszUser, 20)));
    m_pConn->Execute(strSql);
}

double CStockDao::SumMovements(long lProductId, long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT SUM(Qty) FROM STOCK_MOVEMENT WHERE ProductId = %ld AND WarehouseId = %ld"), lProductId, lWarehouseId);
    return m_pConn->QueryDouble(strSql, 0.0);
}

int CStockDao::CountBelowReorder(long lWarehouseId)
{
    CString strSql;

    strSql.Format(_T("SELECT COUNT(*) FROM STOCK_LEVEL S, PRODUCT P WHERE S.ProductId = P.ProductId AND S.WarehouseId = %ld ")
                  _T("AND S.OnHand - S.Allocated + S.OnOrder < P.ReorderPoint"), lWarehouseId);
    return (int)m_pConn->QueryLong(strSql, 0);
}
