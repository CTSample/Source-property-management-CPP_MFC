// Validators.cpp : implementation of the entity validators.
//
#include "stdafx.h"
#include "Rules/Validators.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static void RequireText(LPCTSTR pszField, LPCTSTR pszValue, int nMaxLen)
{
    CString strMsg;

    if (CMdmsUtil::IsBlank(pszValue))
    {
        strMsg.Format(_T("%s is required."), pszField);
        throw new CValidationException(pszField, strMsg, MDMS_E_REQUIRED_FIELD);
    }
    if (lstrlen(pszValue) > nMaxLen)
    {
        strMsg.Format(_T("%s must be at most %d characters."), pszField, nMaxLen);
        throw new CValidationException(pszField, strMsg, MDMS_E_FIELD_TOO_LONG);
    }
}

static void CheckMaxLen(LPCTSTR pszField, LPCTSTR pszValue, int nMaxLen)
{
    CString strMsg;

    if (pszValue != NULL && lstrlen(pszValue) > nMaxLen)
    {
        strMsg.Format(_T("%s must be at most %d characters."), pszField, nMaxLen);
        throw new CValidationException(pszField, strMsg, MDMS_E_FIELD_TOO_LONG);
    }
}

/////////////////////////////////////////////////////////////////////////////
// CCustomerValidator

void CCustomerValidator::Validate(const CCustomerEntity& c)
{
    CString strStatus = CMdmsUtil::Upper(c.strStatus);

    RequireText(_T("Customer code"), c.strCode, 10);
    RequireText(_T("Name"), c.strName, 60);
    RequireText(_T("Billing address"), c.strBillAddr1, 60);
    RequireText(_T("City"), c.strBillCity, 40);
    RequireText(_T("Region"), c.strBillRegion, 20);
    RequireText(_T("Postal code"), c.strBillPostal, 12);
    RequireText(_T("Phone"), c.strPhone, 20);
    CheckMaxLen(_T("Notes"), c.strNotes, 200);
    CheckMaxLen(_T("Trade name"), c.strTradeName, 60);
    if (!CMdmsUtil::IsValidPostalCode(c.strBillPostal))
        throw new CValidationException(_T("Postal code"), _T("Postal code has an invalid format."), MDMS_E_BAD_FORMAT);
    if (c.strBillCountry.GetLength() != 2)
        throw new CValidationException(_T("Country"), _T("Country must be a 2-letter code."), MDMS_E_BAD_FORMAT);
    if (!CMdmsUtil::IsValidEmail(c.strEmail))
        throw new CValidationException(_T("Email"), _T("Email address is not valid."), MDMS_E_BAD_FORMAT);
    if (c.lGroupId <= 0)
        throw new CValidationException(_T("Group"), _T("Customer group is required."), MDMS_E_REQUIRED_FIELD);
    if (c.lTermsId <= 0)
        throw new CValidationException(_T("Terms"), _T("Payment terms are required."), MDMS_E_REQUIRED_FIELD);
    if (strStatus != MDMS_CUST_ACTIVE && strStatus != MDMS_CUST_ON_HOLD && strStatus != MDMS_CUST_INACTIVE)
        throw new CValidationException(_T("Status"), _T("Status must be ACTIVE, ON_HOLD or INACTIVE."), MDMS_E_OUT_OF_RANGE);
    if (c.curCreditLimit.GetStatus() != COleCurrency::valid || c.curCreditLimit < COleCurrency(0, 0))
        throw new CValidationException(_T("Credit limit"), _T("Credit limit must not be negative."), MDMS_E_OUT_OF_RANGE);
    if (c.bTaxExempt && CMdmsUtil::IsBlank(c.strTaxCertNo))
        throw new CValidationException(_T("Tax certificate"), _T("A tax-exempt customer needs a certificate number."),
                                       MDMS_E_REQUIRED_FIELD);
    if (strStatus == MDMS_CUST_ON_HOLD && CMdmsUtil::IsBlank(c.strHoldReason))
        throw new CValidationException(_T("Hold reason"), _T("A hold reason is required when status is ON_HOLD."),
                                       MDMS_E_REQUIRED_FIELD);
}

BOOL CCustomerValidator::IsValid(const CCustomerEntity& cust, CString& strFirstError)
{
    strFirstError.Empty();
    try
    {
        Validate(cust);
    }
    catch (CMdmsException* e)
    {
        strFirstError = e->GetText();
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CProductValidator

void CProductValidator::Validate(const CProductEntity& p)
{
    CString strStatus = CMdmsUtil::Upper(p.strStatus);

    RequireText(_T("SKU"), p.strSku, 16);
    if (!CMdmsUtil::IsValidSku(p.strSku))
        throw new CValidationException(_T("SKU"), _T("SKU may contain only capital letters, digits and '-' (3 to 16)."),
                                       MDMS_E_BAD_FORMAT);
    RequireText(_T("Description"), p.strDescription, 60);
    if (p.lCategoryId <= 0)
        throw new CValidationException(_T("Category"), _T("Category is required."), MDMS_E_REQUIRED_FIELD);
    if (p.lBaseUomId <= 0)
        throw new CValidationException(_T("Base UoM"), _T("Base unit of measure is required."), MDMS_E_REQUIRED_FIELD);
    if (p.lTaxCodeId <= 0)
        throw new CValidationException(_T("Tax code"), _T("Tax code is required."), MDMS_E_REQUIRED_FIELD);
    if (strStatus != _T("ACTIVE") && strStatus != _T("DISCONTINUED") && strStatus != _T("PHASE_OUT"))
        throw new CValidationException(_T("Status"), _T("Status must be ACTIVE, DISCONTINUED or PHASE_OUT."), MDMS_E_OUT_OF_RANGE);
    if (!p.strBarcode.IsEmpty() && !CMdmsUtil::IsValidEan13(p.strBarcode))
        throw new CValidationException(_T("Barcode"), _T("Barcode is not a valid EAN-13."), MDMS_E_BAD_FORMAT);
    if (p.dWeight < 0.0)
        throw new CValidationException(_T("Weight"), _T("Weight must not be negative."), MDMS_E_OUT_OF_RANGE);
    if (p.curStdCost < COleCurrency(0, 0) || p.curLastCost < COleCurrency(0, 0))
        throw new CValidationException(_T("Cost"), _T("Costs must not be negative."), MDMS_E_OUT_OF_RANGE);
    if (p.curListPrice < COleCurrency(0, 0))
        throw new CValidationException(_T("List price"), _T("List price must not be negative."), MDMS_E_OUT_OF_RANGE);
    if (p.dReorderPoint < 0.0 || p.dReorderQty < 0.0)
        throw new CValidationException(_T("Reorder"), _T("Reorder point and quantity must not be negative."), MDMS_E_OUT_OF_RANGE);
}

BOOL CProductValidator::IsValid(const CProductEntity& prod, CString& strFirstError)
{
    strFirstError.Empty();
    try
    {
        Validate(prod);
    }
    catch (CMdmsException* e)
    {
        strFirstError = e->GetText();
        e->Delete();
        return FALSE;
    }
    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// COrderValidator

void COrderValidator::Validate(const COrderEntity& o)
{
    CString strMsg;
    int i;

    if (o.lCustomerId <= 0)
        throw new CValidationException(_T("Customer"), _T("Customer is required."), MDMS_E_REQUIRED_FIELD);
    if (o.lShipToId <= 0)
        throw new CValidationException(_T("Ship-to"), _T("Ship-to address is required."), MDMS_E_REQUIRED_FIELD);
    if (o.lWarehouseId <= 0)
        throw new CValidationException(_T("Warehouse"), _T("Warehouse is required."), MDMS_E_REQUIRED_FIELD);
    if (o.dtOrderDate.GetStatus() != COleDateTime::valid || o.dtRequiredDate.GetStatus() != COleDateTime::valid)
        throw new CValidationException(_T("Dates"), _T("Order date and required date must be valid."), MDMS_E_BAD_FORMAT);
    if (o.dtRequiredDate < o.dtOrderDate)
        throw new CValidationException(_T("Required date"), _T("Required date must not be before the order date."),
                                       MDMS_E_OUT_OF_RANGE);
    CheckMaxLen(_T("Customer reference"), o.strCustRef, 30);
    CheckMaxLen(_T("Notes"), o.strNotes, 200);
    if (o.GetLineCount() == 0)
        throw new CValidationException(_T("Lines"), _T("An order needs at least one line."), MDMS_E_REQUIRED_FIELD);
    if (o.GetLineCount() > MDMS_MAX_ORDER_LINES)
    {
        strMsg.Format(_T("An order may have at most %d lines."), MDMS_MAX_ORDER_LINES);
        throw new CValidationException(_T("Lines"), strMsg, MDMS_E_OUT_OF_RANGE);
    }
    for (i = 0; i < o.GetLineCount(); i++)
    {
        const COrderLineEntity* pLine = o.GetLine(i);

        if (pLine->lProductId <= 0)
        {
            strMsg.Format(_T("Line %d: product is required."), i + 1);
            throw new CValidationException(_T("Product"), strMsg, MDMS_E_REQUIRED_FIELD);
        }
        if (pLine->dQty <= 0.0)
        {
            strMsg.Format(_T("Line %d: quantity must be greater than zero."), i + 1);
            throw new CValidationException(_T("Quantity"), strMsg, MDMS_E_OUT_OF_RANGE);
        }
        if (pLine->curUnitPrice < COleCurrency(0, 0))
        {
            strMsg.Format(_T("Line %d: unit price must not be negative."), i + 1);
            throw new CValidationException(_T("Unit price"), strMsg, MDMS_E_OUT_OF_RANGE);
        }
        if (pLine->dDiscountPct < 0.0 || pLine->dDiscountPct > 0.5)
        {
            strMsg.Format(_T("Line %d: discount must be between 0 and 50 percent."), i + 1);
            throw new CValidationException(_T("Discount"), strMsg, MDMS_E_OUT_OF_RANGE);
        }
    }
}

BOOL COrderValidator::IsValid(const COrderEntity& order, CString& strFirstError)
{
    strFirstError.Empty();
    try
    {
        Validate(order);
    }
    catch (CMdmsException* e)
    {
        strFirstError = e->GetText();
        e->Delete();
        return FALSE;
    }
    return TRUE;
}
