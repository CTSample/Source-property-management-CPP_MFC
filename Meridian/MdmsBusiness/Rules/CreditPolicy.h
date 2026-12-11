// CreditPolicy.h : credit-exposure decision and pricing precedence rules (pure logic, no database).
//
#if !defined(MDMS_CREDITPOLICY_H__INCLUDED_)
#define MDMS_CREDITPOLICY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum ECreditDecision
{
    MDMS_CREDIT_OK = 0,
    MDMS_CREDIT_OVER_LIMIT,        // exposure + order total > limit
    MDMS_CREDIT_OVERDUE,           // invoices older than the tolerance
    MDMS_CREDIT_CUSTOMER_HOLD,     // customer status is not ACTIVE
    MDMS_CREDIT_NO_CREDIT          // limit is zero (cash customer) and terms are not COD
};

struct SCreditInput
{
    CString      strCustomerStatus;
    COleCurrency curCreditLimit;
    COleCurrency curOpenInvoices;    // open invoices less open credit notes less unapplied payments
    COleCurrency curOpenOrders;      // confirmed, not yet invoiced (excluding the order being checked)
    COleCurrency curNewOrderTotal;
    long         lOverdueDays;       // oldest overdue invoice, 0 if none
    long         lOverdueTolerance;  // from SYSTEM_PARAMETER Credit.OverdueTolerance
    BOOL         bCashTerms;         // TERMS code is COD
};

class MDMSBUSINESS_API CCreditPolicy
{
public:
    static ECreditDecision Evaluate(const SCreditInput& in);
    static COleCurrency    Exposure(const SCreditInput& in);        // open invoices + open orders + new order
    static COleCurrency    Available(const SCreditInput& in);       // limit - (invoices + orders), may be negative
    static CString         DescribeDecision(ECreditDecision e);
};

// One quantity-break or group discount candidate (rows of DISCOUNT_RULE, already filtered by date and category).
struct SDiscountCandidate
{
    CString strRuleType;     // QTY_BREAK | GROUP
    double  dMinQty;
    double  dPct;            // fraction
};

class MDMSBUSINESS_API CPricingRules
{
public:
    // Unit price precedence: customer price list item, then standard list item, then product list price.
    // A value of zero or less means "not set" and is skipped.
    static COleCurrency ResolveUnitPrice(const COleCurrency& curCustomerList, const COleCurrency& curStandardList,
                                         const COleCurrency& curProductList);

    // Discount precedence: the best quantity break whose MinQty is met, plus the group discount, capped at maxPct.
    static double ResolveDiscount(const CArray<SDiscountCandidate, SDiscountCandidate&>& candidates, double dQty,
                                  double dCustomerGroupPct, double dMaxPct);

    // Converts a quantity entered in a sales UoM to the base UoM.
    static double ToBaseQty(double dQty, double dConversionFactor);
};

#endif // !defined(MDMS_CREDITPOLICY_H__INCLUDED_)
