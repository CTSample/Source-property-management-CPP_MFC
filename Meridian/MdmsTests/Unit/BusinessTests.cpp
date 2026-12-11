// BusinessTests.cpp : unit tests of MdmsBusiness pure rules (validators, credit policy, pricing precedence)
// and of the MdmsData SQL dialect.  None of these tests touches a database.
//
#include "stdafx.h"
#include <stdio.h>
#include "TestFramework.h"
#include "MdmsCommon/Domain/Entities.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsBusiness/Rules/Validators.h"
#include "MdmsBusiness/Rules/CreditPolicy.h"
#include "MdmsData/Dialect/SqlDialect.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static void MakeValidCustomer(CCustomerEntity& c)
{
    c.Reset();
    c.strCode = _T("C2001");
    c.strName = _T("Test Hardware");
    c.lGroupId = 1;
    c.lTermsId = 1;
    c.strBillAddr1 = _T("1 Main Street");
    c.strBillCity = _T("Chicago");
    c.strBillRegion = _T("IL");
    c.strBillPostal = _T("60601");
    c.strPhone = _T("(312) 555-0100");
    c.strEmail = _T("orders@test.example");
    c.curCreditLimit = COleCurrency(5000, 0);
}

static void MakeValidProduct(CProductEntity& p)
{
    p.Reset();
    p.strSku = _T("FS-9001");
    p.strDescription = _T("Test screw");
    p.lCategoryId = 1;
    p.lBaseUomId = 1;
    p.lTaxCodeId = 1;
}

static void MakeValidOrder(COrderEntity& o)
{
    COrderLineEntity* pLine;

    o.Reset();
    o.lCustomerId = 1;
    o.lShipToId = 1;
    o.lWarehouseId = 1;
    pLine = o.AddLine();
    pLine->lProductId = 1;
    pLine->dQty = 10;
    pLine->curUnitPrice = COleCurrency(2, 5000);     // 2.50 (COleCurrency's 2nd argument is in 1/10000 units)
    pLine->dTaxRate = 0.0725;
}

/////////////////////////////////////////////////////////////////////////////
// customer validator

MDMS_TEST(Validators, ValidCustomerPasses)
{
    CCustomerEntity c;
    CString strErr;

    MakeValidCustomer(c);
    MDMS_CHECK(CCustomerValidator::IsValid(c, strErr));
}

MDMS_TEST(Validators, CustomerNameRequired)
{
    CCustomerEntity c;
    CString strErr;

    MakeValidCustomer(c);
    c.strName = _T("   ");
    MDMS_CHECK(!CCustomerValidator::IsValid(c, strErr));
    MDMS_CHECK_EQ_STR(strErr, _T("Name is required."));
}

MDMS_TEST(Validators, CustomerBadEmailRejected)
{
    CCustomerEntity c;

    MakeValidCustomer(c);
    c.strEmail = _T("not-an-email");
    MDMS_CHECK_THROWS(CCustomerValidator::Validate(c), CValidationException);
}

MDMS_TEST(Validators, CustomerNegativeLimitRejected)
{
    CCustomerEntity c;

    MakeValidCustomer(c);
    c.curCreditLimit = COleCurrency(-1, 0);
    MDMS_CHECK_THROWS(CCustomerValidator::Validate(c), CValidationException);
}

MDMS_TEST(Validators, TaxExemptNeedsCertificate)
{
    CCustomerEntity c;
    CString strErr;

    MakeValidCustomer(c);
    c.bTaxExempt = TRUE;
    MDMS_CHECK(!CCustomerValidator::IsValid(c, strErr));
    c.strTaxCertNo = _T("EX-00100");
    MDMS_CHECK(CCustomerValidator::IsValid(c, strErr));
}

MDMS_TEST(Validators, OnHoldNeedsReason)
{
    CCustomerEntity c;
    CString strErr;

    MakeValidCustomer(c);
    c.strStatus = MDMS_CUST_ON_HOLD;
    MDMS_CHECK(!CCustomerValidator::IsValid(c, strErr));
    c.strHoldReason = _T("Overdue invoices");
    MDMS_CHECK(CCustomerValidator::IsValid(c, strErr));
}

/////////////////////////////////////////////////////////////////////////////
// product validator

MDMS_TEST(Validators, ValidProductPasses)
{
    CProductEntity p;
    CString strErr;

    MakeValidProduct(p);
    MDMS_CHECK(CProductValidator::IsValid(p, strErr));
}

MDMS_TEST(Validators, LowercaseSkuRejected)
{
    CProductEntity p;

    MakeValidProduct(p);
    p.strSku = _T("fs-9001");
    MDMS_CHECK_THROWS(CProductValidator::Validate(p), CValidationException);
}

MDMS_TEST(Validators, ProductBarcodeCheckDigit)
{
    CProductEntity p;
    CString strErr;

    MakeValidProduct(p);
    p.strBarcode = _T("0070010000171");
    MDMS_CHECK(!CProductValidator::IsValid(p, strErr));
    p.strBarcode = _T("4006381333931");
    MDMS_CHECK(CProductValidator::IsValid(p, strErr));
}

MDMS_TEST(Validators, NegativeWeightRejected)
{
    CProductEntity p;

    MakeValidProduct(p);
    p.dWeight = -0.5;
    MDMS_CHECK_THROWS(CProductValidator::Validate(p), CValidationException);
}

/////////////////////////////////////////////////////////////////////////////
// order validator and totals

MDMS_TEST(Validators, ValidOrderPasses)
{
    COrderEntity o;
    CString strErr;

    MakeValidOrder(o);
    MDMS_CHECK(COrderValidator::IsValid(o, strErr));
}

MDMS_TEST(Validators, OrderWithoutLinesRejected)
{
    COrderEntity o;

    MakeValidOrder(o);
    o.ClearLines();
    MDMS_CHECK_THROWS(COrderValidator::Validate(o), CValidationException);
}

MDMS_TEST(Validators, ZeroQuantityRejected)
{
    COrderEntity o;

    MakeValidOrder(o);
    o.GetLine(0)->dQty = 0;
    MDMS_CHECK_THROWS(COrderValidator::Validate(o), CValidationException);
}

MDMS_TEST(Validators, DiscountOverFiftyPercentRejected)
{
    COrderEntity o;

    MakeValidOrder(o);
    o.GetLine(0)->dDiscountPct = 0.51;
    MDMS_CHECK_THROWS(COrderValidator::Validate(o), CValidationException);
}

MDMS_TEST(Validators, RequiredDateBeforeOrderDateRejected)
{
    COrderEntity o;

    MakeValidOrder(o);
    o.dtRequiredDate = CMdmsUtil::AddDays(o.dtOrderDate, -1);
    MDMS_CHECK_THROWS(COrderValidator::Validate(o), CValidationException);
}

MDMS_TEST(Order, RecalculateTotals)
{
    COrderEntity o;
    COrderLineEntity* pLine;

    MakeValidOrder(o);                 // 10 x 2.50 = 25.00, tax 7.25 % = 1.81 (1.8125 rounds half up)
    o.Recalculate();
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(o.curSubTotal), _T("25.00"));
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(o.curTaxTotal), _T("1.81"));
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(o.curTotal), _T("26.81"));

    pLine = o.AddLine();               // second line: 4 x 10.00 less 10 % = 36.00, exempt
    pLine->lProductId = 2;
    pLine->dQty = 4;
    pLine->curUnitPrice = COleCurrency(10, 0);
    pLine->dDiscountPct = 0.10;
    o.Recalculate();
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(o.curSubTotal), _T("61.00"));
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(o.curTotal), _T("62.81"));
    MDMS_CHECK_EQ_INT(o.GetLine(1)->nLineNo, 2);
}

/////////////////////////////////////////////////////////////////////////////
// credit policy

static void MakeCredit(SCreditInput& in)
{
    in.strCustomerStatus = MDMS_CUST_ACTIVE;
    in.curCreditLimit = COleCurrency(10000, 0);
    in.curOpenInvoices = COleCurrency(4000, 0);
    in.curOpenOrders = COleCurrency(2000, 0);
    in.curNewOrderTotal = COleCurrency(3000, 0);
    in.lOverdueDays = 0;
    in.lOverdueTolerance = 10;
    in.bCashTerms = FALSE;
}

MDMS_TEST(Credit, WithinLimitApproved)
{
    SCreditInput in;

    MakeCredit(in);
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OK);
}

MDMS_TEST(Credit, ExactlyAtLimitApproved)
{
    SCreditInput in;

    MakeCredit(in);
    in.curNewOrderTotal = COleCurrency(4000, 0);
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OK);
}

MDMS_TEST(Credit, OverLimitRefused)
{
    SCreditInput in;

    MakeCredit(in);
    in.curNewOrderTotal = COleCurrency(4000, 100);   // 4000.01, one cent over the limit
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OVER_LIMIT);
}

MDMS_TEST(Credit, OverdueBeyondToleranceRefused)
{
    SCreditInput in;

    MakeCredit(in);
    in.lOverdueDays = 11;
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OVERDUE);
    in.lOverdueDays = 10;
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OK);
}

MDMS_TEST(Credit, OnHoldCustomerRefused)
{
    SCreditInput in;

    MakeCredit(in);
    in.strCustomerStatus = MDMS_CUST_ON_HOLD;
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_CUSTOMER_HOLD);
}

MDMS_TEST(Credit, CashCustomerSkipsLimit)
{
    SCreditInput in;

    MakeCredit(in);
    in.curCreditLimit = COleCurrency(0, 0);
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_NO_CREDIT);
    in.bCashTerms = TRUE;
    MDMS_CHECK_EQ_INT(CCreditPolicy::Evaluate(in), MDMS_CREDIT_OK);
}

MDMS_TEST(Credit, AvailableMayBeNegative)
{
    SCreditInput in;

    MakeCredit(in);
    in.curCreditLimit = COleCurrency(5000, 0);
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CCreditPolicy::Available(in)), _T("-1000.00"));
}

/////////////////////////////////////////////////////////////////////////////
// pricing precedence

MDMS_TEST(Pricing, CustomerListWins)
{
    COleCurrency cur = CPricingRules::ResolveUnitPrice(COleCurrency(9, 0), COleCurrency(10, 0), COleCurrency(12, 0));

    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(cur), _T("9.00"));
}

MDMS_TEST(Pricing, FallsBackToStandardThenProduct)
{
    COleCurrency zero(0, 0);

    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CPricingRules::ResolveUnitPrice(zero, COleCurrency(10, 0), COleCurrency(12, 0))), _T("10.00"));
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CPricingRules::ResolveUnitPrice(zero, zero, COleCurrency(12, 0))), _T("12.00"));
}

static void AddCandidate(CArray<SDiscountCandidate, SDiscountCandidate&>& list, LPCTSTR pszType, double dMinQty, double dPct)
{
    SDiscountCandidate c;

    c.strRuleType = pszType;
    c.dMinQty = dMinQty;
    c.dPct = dPct;
    list.Add(c);
}

MDMS_TEST(Pricing, BestQuantityBreakApplies)
{
    CArray<SDiscountCandidate, SDiscountCandidate&> list;

    AddCandidate(list, _T("QTY_BREAK"), 10, 0.05);
    AddCandidate(list, _T("QTY_BREAK"), 50, 0.10);
    MDMS_CHECK_NEAR(CPricingRules::ResolveDiscount(list, 5, 0.0, 0.5), 0.0, 0.00001);
    MDMS_CHECK_NEAR(CPricingRules::ResolveDiscount(list, 10, 0.0, 0.5), 0.05, 0.00001);
    MDMS_CHECK_NEAR(CPricingRules::ResolveDiscount(list, 75, 0.0, 0.5), 0.10, 0.00001);
}

MDMS_TEST(Pricing, GroupDiscountAddsAndIsCapped)
{
    CArray<SDiscountCandidate, SDiscountCandidate&> list;

    AddCandidate(list, _T("QTY_BREAK"), 10, 0.30);
    AddCandidate(list, _T("GROUP"), 0, 0.02);
    MDMS_CHECK_NEAR(CPricingRules::ResolveDiscount(list, 20, 0.03, 0.5), 0.35, 0.00001);
    MDMS_CHECK_NEAR(CPricingRules::ResolveDiscount(list, 20, 0.03, 0.20), 0.20, 0.00001);
}

MDMS_TEST(Pricing, UomConversion)
{
    MDMS_CHECK_NEAR(CPricingRules::ToBaseQty(3, 12), 36.0, 0.00001);
    MDMS_CHECK_NEAR(CPricingRules::ToBaseQty(2.5, 0), 2.5, 0.00001);
}

/////////////////////////////////////////////////////////////////////////////
// SQL dialect

MDMS_TEST(Dialect, JetAndSqlServerLiterals)
{
    CSqlDialect jet(MDMS_PROFILE_JET);
    CSqlDialect ss(MDMS_PROFILE_SQLSERVER);
    COleDateTime dt(2001, 9, 14, 0, 0, 0);

    MDMS_CHECK_EQ_STR(jet.NowExpr(), _T("Now()"));
    MDMS_CHECK_EQ_STR(ss.NowExpr(), _T("GETDATE()"));
    MDMS_CHECK_EQ_STR(jet.DateOnlyLiteral(dt), _T("#2001-09-14 00:00:00#"));
    MDMS_CHECK_EQ_STR(ss.DateOnlyLiteral(dt), _T("'2001-09-14 00:00:00'"));
    MDMS_CHECK_EQ_STR(jet.BoolLiteral(TRUE), _T("True"));
    MDMS_CHECK_EQ_STR(ss.BoolLiteral(FALSE), _T("0"));
    MDMS_CHECK_EQ_STR(jet.Concat(_T("a"), _T("b")), _T("a & b"));
    MDMS_CHECK_EQ_STR(ss.Concat(_T("a"), _T("b")), _T("a + b"));
}

MDMS_TEST(Dialect, NullHandlingAndQuoting)
{
    CSqlDialect d(MDMS_PROFILE_JET);

    MDMS_CHECK_EQ_STR(d.NullOrString(_T("  ")), _T("NULL"));
    MDMS_CHECK_EQ_STR(d.NullOrString(_T("O'Neil")), _T("'O''Neil'"));
    MDMS_CHECK_EQ_STR(d.NullOrLong(0), _T("NULL"));
    MDMS_CHECK_EQ_STR(d.NullOrLong(42), _T("42"));
    MDMS_CHECK_EQ_STR(d.LikePrefix(_T("Ap")), _T("'Ap%'"));
    MDMS_CHECK_EQ_STR(d.LikeContains(_T("x'y")), _T("'%x''y%'"));
}

MDMS_TEST(Dialect, ParseProfileAndOdbcDate)
{
    COleDateTime dt;

    MDMS_CHECK_EQ_INT(CSqlDialect::ParseProfile(_T("sqlserver")), MDMS_PROFILE_SQLSERVER);
    MDMS_CHECK_EQ_INT(CSqlDialect::ParseProfile(_T("JET")), MDMS_PROFILE_JET);
    MDMS_CHECK(CSqlDialect::ParseOdbcDate(_T("2001-09-14 09:12:44"), dt));
    MDMS_CHECK_EQ_INT(dt.GetHour(), 9);
    MDMS_CHECK(!CSqlDialect::ParseOdbcDate(_T("garbage"), dt));
}
