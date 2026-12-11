// Entities.h : plain data holders for the core business objects (no database or UI knowledge).
//
// Each entity mirrors one table of database\*\schema.sql.  Money is COleCurrency, quantities are double,
// nullable dates use COleDateTime::SetStatus(null).  Copying is by value (compiler-generated).
//
#if !defined(MDMS_ENTITIES_H__INCLUDED_)
#define MDMS_ENTITIES_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsCommon/MdmsConstants.h"

class MDMSCOMMON_API CCustomerEntity
{
public:
    CCustomerEntity() { Reset(); }
    void Reset();
    BOOL IsNew() const { return lCustomerId == 0; }

    long         lCustomerId;
    CString      strCode;
    CString      strName;
    CString      strTradeName;
    long         lGroupId;
    CString      strStatus;          // MDMS_CUST_*
    BOOL         bTaxExempt;
    CString      strTaxCertNo;
    CString      strBillAddr1;
    CString      strBillAddr2;
    CString      strBillCity;
    CString      strBillRegion;
    CString      strBillPostal;
    CString      strBillCountry;
    CString      strPhone;
    CString      strFax;
    CString      strEmail;
    CString      strSalesperson;
    long         lPriceListId;
    long         lTermsId;
    COleCurrency curCreditLimit;
    CString      strHoldReason;
    CString      strNotes;
};

class MDMSCOMMON_API CProductEntity
{
public:
    CProductEntity() { Reset(); }
    void Reset();
    BOOL IsNew() const { return lProductId == 0; }

    long         lProductId;
    CString      strSku;
    CString      strDescription;
    long         lCategoryId;
    CString      strStatus;          // ACTIVE | DISCONTINUED | PHASE_OUT
    long         lBaseUomId;
    double       dWeight;
    CString      strBarcode;
    COleCurrency curStdCost;
    COleCurrency curLastCost;
    COleCurrency curListPrice;
    long         lTaxCodeId;
    double       dReorderPoint;
    double       dReorderQty;
    long         lPreferredSupplierId;   // 0 = none
};

class MDMSCOMMON_API CSupplierEntity
{
public:
    CSupplierEntity() { Reset(); }
    void Reset();

    long         lSupplierId;
    CString      strCode;
    CString      strName;
    CString      strStatus;
    long         lLeadTimeDays;
    COleCurrency curMinOrderValue;
    long         lTermsId;
    BOOL         bPreferred;
    CString      strEmail;
    CString      strPhone;
};

class MDMSCOMMON_API COrderLineEntity
{
public:
    COrderLineEntity() { Reset(); }
    void Reset();

    long         lLineId;
    long         lOrderId;
    int          nLineNo;
    long         lProductId;
    CString      strDescription;
    double       dQty;
    long         lUomId;
    COleCurrency curUnitPrice;
    double       dDiscountPct;           // fraction, 0.05 = 5 %
    long         lTaxCodeId;
    double       dTaxRate;               // fraction, filled by the pricing engine
    COleCurrency curLineTotal;           // net of discount, before tax
    double       dQtyAllocated;
    double       dQtyShipped;
    CString      strLineStatus;
};

class MDMSCOMMON_API COrderEntity
{
public:
    COrderEntity() { Reset(); }
    void Reset();
    BOOL IsNew() const { return lOrderId == 0; }

    // Recomputes SubTotal / TaxTotal / Total from the lines (each line rounded to 2 decimals).
    void Recalculate();
    COrderLineEntity* AddLine();
    void ClearLines();
    int  GetLineCount() const { return m_lines.GetSize(); }
    COrderLineEntity* GetLine(int nIndex) const { return m_lines.GetAt(nIndex); }

    long          lOrderId;
    CString       strOrderNo;
    long          lCustomerId;
    long          lShipToId;
    long          lWarehouseId;
    COleDateTime  dtOrderDate;
    COleDateTime  dtRequiredDate;
    CString       strCustRef;
    long          lTermsId;
    CString       strSalesperson;
    CString       strStatus;
    COleCurrency  curSubTotal;
    COleCurrency  curTaxTotal;
    COleCurrency  curTotal;
    CString       strNotes;
    CString       strSource;

    ~COrderEntity();
private:
    COrderEntity(const COrderEntity&);               // not copyable: owns its lines
    COrderEntity& operator=(const COrderEntity&);
    CTypedPtrArray<CPtrArray, COrderLineEntity*> m_lines;
};

class MDMSCOMMON_API CUserEntity
{
public:
    CUserEntity() { Reset(); }
    CUserEntity(const CUserEntity& src) { *this = src; }
    CUserEntity& operator=(const CUserEntity& src);    // CStringArray cannot be copied implicitly
    void Reset();

    long    lUserId;
    CString strUserName;
    CString strFullName;
    CString strEmail;
    BOOL    bMustChange;
    BOOL    bActive;
    BOOL    bLocked;
    int     nFailedLogins;
    long    lDefaultWarehouseId;
    CStringArray roles;
};

#endif // !defined(MDMS_ENTITIES_H__INCLUDED_)
