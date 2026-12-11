// Entities.cpp : implementation of the core domain entities.
//
#include "stdafx.h"
#include "Domain/Entities.h"
#include "Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CCustomerEntity::Reset()
{
    lCustomerId = 0;
    strCode.Empty();
    strName.Empty();
    strTradeName.Empty();
    lGroupId = 0;
    strStatus = MDMS_CUST_ACTIVE;
    bTaxExempt = FALSE;
    strTaxCertNo.Empty();
    strBillAddr1.Empty();
    strBillAddr2.Empty();
    strBillCity.Empty();
    strBillRegion.Empty();
    strBillPostal.Empty();
    strBillCountry = _T("US");
    strPhone.Empty();
    strFax.Empty();
    strEmail.Empty();
    strSalesperson.Empty();
    lPriceListId = 0;
    lTermsId = 0;
    curCreditLimit = COleCurrency(0, 0);
    strHoldReason.Empty();
    strNotes.Empty();
}

void CProductEntity::Reset()
{
    lProductId = 0;
    strSku.Empty();
    strDescription.Empty();
    lCategoryId = 0;
    strStatus = _T("ACTIVE");
    lBaseUomId = 0;
    dWeight = 0.0;
    strBarcode.Empty();
    curStdCost = COleCurrency(0, 0);
    curLastCost = COleCurrency(0, 0);
    curListPrice = COleCurrency(0, 0);
    lTaxCodeId = 0;
    dReorderPoint = 0.0;
    dReorderQty = 0.0;
    lPreferredSupplierId = 0;
}

void CSupplierEntity::Reset()
{
    lSupplierId = 0;
    strCode.Empty();
    strName.Empty();
    strStatus = _T("ACTIVE");
    lLeadTimeDays = 7;
    curMinOrderValue = COleCurrency(0, 0);
    lTermsId = 0;
    bPreferred = FALSE;
    strEmail.Empty();
    strPhone.Empty();
}

void COrderLineEntity::Reset()
{
    lLineId = 0;
    lOrderId = 0;
    nLineNo = 0;
    lProductId = 0;
    strDescription.Empty();
    dQty = 0.0;
    lUomId = 0;
    curUnitPrice = COleCurrency(0, 0);
    dDiscountPct = 0.0;
    lTaxCodeId = 0;
    dTaxRate = 0.0;
    curLineTotal = COleCurrency(0, 0);
    dQtyAllocated = 0.0;
    dQtyShipped = 0.0;
    strLineStatus = _T("OPEN");
}

COrderEntity::~COrderEntity()
{
    ClearLines();
}

void COrderEntity::Reset()
{
    ClearLines();
    lOrderId = 0;
    strOrderNo.Empty();
    lCustomerId = 0;
    lShipToId = 0;
    lWarehouseId = 0;
    dtOrderDate = CMdmsUtil::Today();
    dtRequiredDate = CMdmsUtil::AddDays(CMdmsUtil::Today(), 7);
    strCustRef.Empty();
    lTermsId = 0;
    strSalesperson.Empty();
    strStatus = _T("OPEN");
    curSubTotal = COleCurrency(0, 0);
    curTaxTotal = COleCurrency(0, 0);
    curTotal = COleCurrency(0, 0);
    strNotes.Empty();
    strSource = _T("MANUAL");
}

COrderLineEntity* COrderEntity::AddLine()
{
    COrderLineEntity* pLine = new COrderLineEntity;

    pLine->nLineNo = m_lines.GetSize() + 1;
    m_lines.Add(pLine);
    return pLine;
}

void COrderEntity::ClearLines()
{
    int i;

    for (i = 0; i < m_lines.GetSize(); i++)
        delete m_lines.GetAt(i);
    m_lines.RemoveAll();
}

void COrderEntity::Recalculate()
{
    COleCurrency curSub(0, 0);
    COleCurrency curTax(0, 0);
    int i;

    for (i = 0; i < m_lines.GetSize(); i++)
    {
        COrderLineEntity* pLine = m_lines.GetAt(i);
        COleCurrency curGross = CMdmsUtil::MultiplyMoney(pLine->curUnitPrice, pLine->dQty, 4);

        pLine->curLineTotal = CMdmsUtil::MultiplyMoney(curGross, 1.0 - pLine->dDiscountPct, 2);
        curSub += pLine->curLineTotal;
        curTax += CMdmsUtil::MultiplyMoney(pLine->curLineTotal, pLine->dTaxRate, 2);
    }
    curSubTotal = curSub;
    curTaxTotal = curTax;
    curTotal = curSub + curTax;
}

void CUserEntity::Reset()
{
    lUserId = 0;
    strUserName.Empty();
    strFullName.Empty();
    strEmail.Empty();
    bMustChange = FALSE;
    bActive = TRUE;
    bLocked = FALSE;
    nFailedLogins = 0;
    lDefaultWarehouseId = 0;
    roles.RemoveAll();
}

CUserEntity& CUserEntity::operator=(const CUserEntity& src)
{
    if (this != &src)
    {
        lUserId = src.lUserId;
        strUserName = src.strUserName;
        strFullName = src.strFullName;
        strEmail = src.strEmail;
        bMustChange = src.bMustChange;
        bActive = src.bActive;
        bLocked = src.bLocked;
        nFailedLogins = src.nFailedLogins;
        lDefaultWarehouseId = src.lDefaultWarehouseId;
        roles.RemoveAll();
        roles.Copy(src.roles);
    }
    return *this;
}
