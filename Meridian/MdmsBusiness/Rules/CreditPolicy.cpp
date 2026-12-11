// CreditPolicy.cpp : implementation of CCreditPolicy and CPricingRules.
//
#include "stdafx.h"
#include "Rules/CreditPolicy.h"
#include "MdmsCommon/MdmsConstants.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

COleCurrency CCreditPolicy::Exposure(const SCreditInput& in)
{
    return in.curOpenInvoices + in.curOpenOrders + in.curNewOrderTotal;
}

COleCurrency CCreditPolicy::Available(const SCreditInput& in)
{
    return in.curCreditLimit - (in.curOpenInvoices + in.curOpenOrders);
}

ECreditDecision CCreditPolicy::Evaluate(const SCreditInput& in)
{
    if (!CMdmsUtil::EqualsNoCase(in.strCustomerStatus, MDMS_CUST_ACTIVE))
        return MDMS_CREDIT_CUSTOMER_HOLD;
    if (in.lOverdueDays > in.lOverdueTolerance)
        return MDMS_CREDIT_OVERDUE;
    if (in.bCashTerms)
        return MDMS_CREDIT_OK;
    if (in.curCreditLimit <= COleCurrency(0, 0))
        return MDMS_CREDIT_NO_CREDIT;
    if (Exposure(in) > in.curCreditLimit)
        return MDMS_CREDIT_OVER_LIMIT;
    return MDMS_CREDIT_OK;
}

CString CCreditPolicy::DescribeDecision(ECreditDecision e)
{
    switch (e)
    {
    case MDMS_CREDIT_OK:            return _T("Credit approved");
    case MDMS_CREDIT_OVER_LIMIT:    return _T("Credit limit exceeded");
    case MDMS_CREDIT_OVERDUE:       return _T("Customer has overdue invoices");
    case MDMS_CREDIT_CUSTOMER_HOLD: return _T("Customer is on hold or inactive");
    case MDMS_CREDIT_NO_CREDIT:     return _T("Customer has no credit limit");
    }
    return _T("Unknown credit decision");
}

/////////////////////////////////////////////////////////////////////////////
// CPricingRules

COleCurrency CPricingRules::ResolveUnitPrice(const COleCurrency& curCustomerList, const COleCurrency& curStandardList,
                                             const COleCurrency& curProductList)
{
    COleCurrency zero(0, 0);

    if (curCustomerList.GetStatus() == COleCurrency::valid && curCustomerList > zero)
        return curCustomerList;
    if (curStandardList.GetStatus() == COleCurrency::valid && curStandardList > zero)
        return curStandardList;
    return curProductList;
}

double CPricingRules::ResolveDiscount(const CArray<SDiscountCandidate, SDiscountCandidate&>& candidates, double dQty,
                                      double dCustomerGroupPct, double dMaxPct)
{
    double dBestBreak = 0.0;
    double dBestBreakQty = -1.0;
    double dGroup = dCustomerGroupPct;
    double dTotal;
    int i;

    for (i = 0; i < candidates.GetSize(); i++)
    {
        const SDiscountCandidate& c = candidates.GetAt(i);

        if (c.strRuleType == _T("QTY_BREAK"))
        {
            if (dQty >= c.dMinQty && c.dMinQty > dBestBreakQty)
            {
                dBestBreakQty = c.dMinQty;
                dBestBreak = c.dPct;
            }
        }
        else if (c.strRuleType == _T("GROUP"))
        {
            dGroup += c.dPct;
        }
    }
    dTotal = dBestBreak + dGroup;
    if (dTotal < 0.0)
        dTotal = 0.0;
    if (dTotal > dMaxPct)
        dTotal = dMaxPct;
    return dTotal;
}

double CPricingRules::ToBaseQty(double dQty, double dConversionFactor)
{
    if (dConversionFactor <= 0.0)
        dConversionFactor = 1.0;
    return CMdmsUtil::RoundQty(dQty * dConversionFactor, 3);
}
