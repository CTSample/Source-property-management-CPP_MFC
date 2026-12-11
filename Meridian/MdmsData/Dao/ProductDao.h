// ProductDao.h : PRODUCT, STOCK_LEVEL and STOCK_MOVEMENT access.
//
#if !defined(MDMS_PRODUCTDAO_H__INCLUDED_)
#define MDMS_PRODUCTDAO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Dao/DaoBase.h"
#include "MdmsCommon/Domain/Entities.h"

class MDMSDATA_API CProductDao : public CDaoBase
{
public:
    CProductDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    BOOL FindById(long lProductId, CProductEntity& prod);
    BOOL FindBySku(LPCTSTR pszSku, CProductEntity& prod);
    BOOL SkuExists(LPCTSTR pszSku, long lExceptId);
    long Insert(const CProductEntity& prod, LPCTSTR pszActor);
    void Update(const CProductEntity& prod, LPCTSTR pszActor);
    int  Search(LPCTSTR pszText, int nMaxRows, CTypedPtrArray<CPtrArray, CProductEntity*>& results);
    int  CountAll();

    // Unit conversion: base-unit quantity for one of the product's alternative UoMs (1.0 when base).
    double GetConversionFactor(long lProductId, long lUomId);

    // Product tax rate (fraction) through TAX_CODE.
    double GetTaxRate(long lProductId);

private:
    void FillProduct(CDbResult& rs, CProductEntity& prod);
    static const TCHAR* const SELECT_PRODUCT;
};

class MDMSDATA_API CStockDao : public CDaoBase
{
public:
    CStockDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    double GetOnHand(long lProductId, long lWarehouseId);
    double GetAllocated(long lProductId, long lWarehouseId);
    double GetAvailable(long lProductId, long lWarehouseId);          // OnHand - Allocated
    COleCurrency GetAvgCost(long lProductId, long lWarehouseId);
    BOOL   HasLevel(long lProductId, long lWarehouseId);

    // Adds the signed deltas to STOCK_LEVEL (creating the row if needed).
    void   ApplyDelta(long lProductId, long lWarehouseId, double dOnHandDelta, double dAllocatedDelta, double dOnOrderDelta);
    void   SetAvgCost(long lProductId, long lWarehouseId, const COleCurrency& cur);

    // Writes the ledger row.  nType values map to MovementType text via MovementName().
    void   AddMovement(long lProductId, long lWarehouseId, LPCTSTR pszType, double dQty, const COleCurrency& curUnitCost,
                       LPCTSTR pszRefType, long lRefId, long lReasonId, LPCTSTR pszUser);
    double SumMovements(long lProductId, long lWarehouseId);          // must equal OnHand (consistency check)
    int    CountBelowReorder(long lWarehouseId);
};

#endif // !defined(MDMS_PRODUCTDAO_H__INCLUDED_)
