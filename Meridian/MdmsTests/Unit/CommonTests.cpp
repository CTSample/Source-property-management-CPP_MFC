// CommonTests.cpp : unit tests of MdmsCommon (strings, money, dates, validation, crypto, CSV, config, entities, hub).
//
#include "stdafx.h"
#include "TestFramework.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Infrastructure/Crypto.h"
#include "MdmsCommon/Infrastructure/CsvFile.h"
#include "MdmsCommon/Infrastructure/MdmsConfig.h"
#include "MdmsCommon/Infrastructure/EventHub.h"
#include "MdmsCommon/Infrastructure/Logger.h"
#include "MdmsCommon/Domain/Entities.h"
#include "MdmsCommon/Exceptions/MdmsException.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ------------------------------------------------------------------ strings
MDMS_TEST(Util, TrimAndUpper)
{
    MDMS_CHECK_EQ_STR(CMdmsUtil::Trim("  abc \t"), "abc");
    MDMS_CHECK_EQ_STR(CMdmsUtil::Upper("aBc-1"), "ABC-1");
    MDMS_CHECK(CMdmsUtil::IsBlank("  \t"));
    MDMS_CHECK(CMdmsUtil::IsBlank(NULL));
    MDMS_CHECK(!CMdmsUtil::IsBlank(" x "));
}

MDMS_TEST(Util, SplitJoin)
{
    CStringArray parts;

    MDMS_CHECK_EQ_INT(CMdmsUtil::Split("a,b,,c", ',', parts), 4);
    MDMS_CHECK_EQ_STR(parts[2], "");
    MDMS_CHECK_EQ_STR(CMdmsUtil::Join(parts, "|"), "a|b||c");
}

MDMS_TEST(Util, QuoteSqlDoublesQuotes)
{
    MDMS_CHECK_EQ_STR(CMdmsUtil::QuoteSql("O'Neil"), "'O''Neil'");
    MDMS_CHECK_EQ_STR(CMdmsUtil::QuoteSql(""), "''");
    MDMS_CHECK_EQ_STR(CMdmsUtil::LikePattern("O'N"), "'O''N%'");
}

MDMS_TEST(Util, ParseNumbers)
{
    long l = 0;
    double d = 0;

    MDMS_CHECK(CMdmsUtil::ParseInt(" -42 ", l));
    MDMS_CHECK_EQ_INT(l, -42);
    MDMS_CHECK(!CMdmsUtil::ParseInt("4x2", l));
    MDMS_CHECK(!CMdmsUtil::ParseInt("-", l));
    MDMS_CHECK(CMdmsUtil::ParseDouble("12.50", d));
    MDMS_CHECK_NEAR(d, 12.5, 0.0001);
    MDMS_CHECK(!CMdmsUtil::ParseDouble("1.2.3", d));
    MDMS_CHECK(!CMdmsUtil::ParseDouble("", d));
}

MDMS_TEST(Util, PadAndTruncate)
{
    MDMS_CHECK_EQ_STR(CMdmsUtil::PadLeft("42", 6, '0'), "000042");
    MDMS_CHECK_EQ_STR(CMdmsUtil::PadRight("ab", 4, '.'), "ab..");
    MDMS_CHECK_EQ_STR(CMdmsUtil::Truncate("abcdef", 3), "abc");
    MDMS_CHECK_EQ_STR(CMdmsUtil::Truncate("ab", 3), "ab");
}

// ------------------------------------------------------------------ money
MDMS_TEST(Money, RoundHalfAwayFromZero)
{
    COleCurrency c = CMdmsUtil::MoneyFromDouble(2.345);
    COleCurrency n = CMdmsUtil::MoneyFromDouble(-2.345);

    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CMdmsUtil::RoundMoney(c, 2)), "2.35");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CMdmsUtil::RoundMoney(n, 2)), "-2.35");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(CMdmsUtil::RoundMoney(c, 0)), "2.00");
}

MDMS_TEST(Money, FormatWithThousands)
{
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoneyDisplay(CMdmsUtil::MoneyFromDouble(1234567.5)), "1,234,567.50");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoneyDisplay(CMdmsUtil::MoneyFromDouble(-999.99)), "-999.99");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoneyDisplay(CMdmsUtil::MoneyFromDouble(12.0)), "12.00");
}

MDMS_TEST(Money, ParseAcceptsSymbols)
{
    COleCurrency c;

    MDMS_CHECK(CMdmsUtil::ParseMoney("$1,250.75", c));
    MDMS_CHECK_NEAR(CMdmsUtil::MoneyToDouble(c), 1250.75, 0.0001);
    MDMS_CHECK(!CMdmsUtil::ParseMoney("abc", c));
}

MDMS_TEST(Money, MultiplyRoundsToCents)
{
    COleCurrency unit = CMdmsUtil::MoneyFromDouble(3.10);
    COleCurrency total = CMdmsUtil::MultiplyMoney(unit, 7.0, 2);

    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(total), "21.70");
}

MDMS_TEST(Money, QtyRounding)
{
    MDMS_CHECK_NEAR(CMdmsUtil::RoundQty(1.2345, 3), 1.235, 0.00001);
    MDMS_CHECK_NEAR(CMdmsUtil::RoundQty(-1.2345, 3), -1.235, 0.00001);
}

// ------------------------------------------------------------------ dates
MDMS_TEST(Dates, IsoRoundTrip)
{
    COleDateTime dt;

    MDMS_CHECK(CMdmsUtil::ParseIsoDate("2001-09-14", dt));
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatIsoDate(dt), "2001-09-14");
    MDMS_CHECK(!CMdmsUtil::ParseIsoDate("2001-13-45", dt));
    MDMS_CHECK(!CMdmsUtil::ParseIsoDate("garbage", dt));
}

MDMS_TEST(Dates, EndOfMonthIncludingLeapYear)
{
    MDMS_CHECK_EQ_INT(CMdmsUtil::EndOfMonth(2001, 2).GetDay(), 28);
    MDMS_CHECK_EQ_INT(CMdmsUtil::EndOfMonth(2000, 2).GetDay(), 29);
    MDMS_CHECK_EQ_INT(CMdmsUtil::EndOfMonth(2001, 12).GetDay(), 31);
    MDMS_CHECK_EQ_INT(CMdmsUtil::EndOfMonth(2001, 4).GetDay(), 30);
}

MDMS_TEST(Dates, DaysBetweenAndAdd)
{
    COleDateTime a;
    COleDateTime b;

    CMdmsUtil::ParseIsoDate("2001-01-30", a);
    b = CMdmsUtil::AddDays(a, 5);
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatIsoDate(b), "2001-02-04");
    MDMS_CHECK_EQ_INT(CMdmsUtil::DaysBetween(a, b), 5);
    MDMS_CHECK_EQ_INT(CMdmsUtil::DaysBetween(b, a), -5);
}

// ------------------------------------------------------------------ validation helpers
MDMS_TEST(Validation, Ean13CheckDigit)
{
    MDMS_CHECK_EQ_INT(CMdmsUtil::Ean13CheckDigit("400638133393"), '1');
    MDMS_CHECK(CMdmsUtil::IsValidEan13("4006381333931"));
    MDMS_CHECK(!CMdmsUtil::IsValidEan13("4006381333932"));
    MDMS_CHECK(!CMdmsUtil::IsValidEan13("12345"));
    MDMS_CHECK_EQ_INT(CMdmsUtil::Ean13CheckDigit("12AB"), '?');
}

MDMS_TEST(Validation, Sku)
{
    MDMS_CHECK(CMdmsUtil::IsValidSku("FS-1001"));
    MDMS_CHECK(!CMdmsUtil::IsValidSku("fs-1001"));
    MDMS_CHECK(!CMdmsUtil::IsValidSku("AB"));
    MDMS_CHECK(!CMdmsUtil::IsValidSku("ABCDEFGHIJKLMNOPQ"));
    MDMS_CHECK(!CMdmsUtil::IsValidSku("AB 12"));
}

MDMS_TEST(Validation, Email)
{
    MDMS_CHECK(CMdmsUtil::IsValidEmail("orders@apex.example"));
    MDMS_CHECK(!CMdmsUtil::IsValidEmail("orders@apex"));
    MDMS_CHECK(!CMdmsUtil::IsValidEmail("@apex.example"));
    MDMS_CHECK(!CMdmsUtil::IsValidEmail("a b@apex.example"));
    MDMS_CHECK(!CMdmsUtil::IsValidEmail("a@b@apex.example"));
}

MDMS_TEST(Validation, PostalCode)
{
    MDMS_CHECK(CMdmsUtil::IsValidPostalCode("60601"));
    MDMS_CHECK(CMdmsUtil::IsValidPostalCode("SW1A 1AA"));
    MDMS_CHECK(!CMdmsUtil::IsValidPostalCode("12"));
    MDMS_CHECK(!CMdmsUtil::IsValidPostalCode("12#45"));
}

// ------------------------------------------------------------------ crypto
MDMS_TEST(Crypto, Md5KnownVector)
{
    MDMS_CHECK_EQ_STR(CCrypto::Md5Hex("abc"), "900150983cd24fb0d6963f7d28e17f72");
    MDMS_CHECK_EQ_STR(CCrypto::Md5Hex(""), "d41d8cd98f00b204e9800998ecf8427e");
}

// Spec section 21 / seed contract: MD5(salt + password), salt fixed per demo user.
MDMS_TEST(Crypto, SeededAdminHashMatchesGenerator)
{
    MDMS_CHECK_EQ_STR(CCrypto::HashPassword("a2e1f5792d2ba6f6", "Demo#2001"), "00bbd732bff00ee4b1228166ef31b3af");
    MDMS_CHECK_EQ_STR(CCrypto::Md5Hex("mdms-demo:admin").Left(16), "a2e1f5792d2ba6f6");
}

MDMS_TEST(Crypto, SaltIsRandomHex16)
{
    CString s1 = CCrypto::GenerateSalt();
    CString s2 = CCrypto::GenerateSalt();
    int i;

    MDMS_CHECK_EQ_INT(s1.GetLength(), 16);
    for (i = 0; i < s1.GetLength(); i++)
        MDMS_CHECK((s1[i] >= '0' && s1[i] <= '9') || (s1[i] >= 'a' && s1[i] <= 'f'));
    MDMS_CHECK(s1 != s2);
}

MDMS_TEST(Crypto, DifferentSaltDifferentHash)
{
    MDMS_CHECK(CCrypto::HashPassword("aaaa", "pw1234") != CCrypto::HashPassword("bbbb", "pw1234"));
    MDMS_CHECK(CCrypto::HashesEqual("abc", "abc"));
    MDMS_CHECK(!CCrypto::HashesEqual("abc", "abd"));
    MDMS_CHECK(!CCrypto::HashesEqual("abc", "abcd"));
}

MDMS_TEST(Crypto, PasswordPolicy)
{
    CString strReason;

    MDMS_CHECK(!CCrypto::CheckPasswordPolicy("ab1", "bob", 6, strReason));
    MDMS_CHECK(!CCrypto::CheckPasswordPolicy("abcdefgh", "bob", 6, strReason));
    MDMS_CHECK(!CCrypto::CheckPasswordPolicy("12345678", "bob", 6, strReason));
    MDMS_CHECK(!CCrypto::CheckPasswordPolicy("BOB", "bob", 3, strReason));
    MDMS_CHECK(CCrypto::CheckPasswordPolicy("Demo#2001", "admin", 6, strReason));
    MDMS_CHECK(strReason.IsEmpty());
}

// ------------------------------------------------------------------ CSV
MDMS_TEST(Csv, EscapeRules)
{
    MDMS_CHECK_EQ_STR(CCsv::EscapeField("plain"), "plain");
    MDMS_CHECK_EQ_STR(CCsv::EscapeField("a,b"), "\"a,b\"");
    MDMS_CHECK_EQ_STR(CCsv::EscapeField("say \"hi\""), "\"say \"\"hi\"\"\"");
}

MDMS_TEST(Csv, RoundTripLine)
{
    CStringArray in;
    CStringArray out;

    in.Add("Apex, Inc");
    in.Add("");
    in.Add("12\"pipe");
    in.Add("x");
    MDMS_CHECK(CCsv::ParseLine(CCsv::FormatLine(in), out));
    MDMS_CHECK_EQ_INT(out.GetSize(), 4);
    MDMS_CHECK_EQ_STR(out[0], "Apex, Inc");
    MDMS_CHECK_EQ_STR(out[1], "");
    MDMS_CHECK_EQ_STR(out[2], "12\"pipe");
}

MDMS_TEST(Csv, OpenQuoteContinuesOnNextLine)
{
    CStringArray out;

    MDMS_CHECK(!CCsv::ParseLine("a,\"unfinished", out));
    MDMS_CHECK(CCsv::ParseLine("a,\"done\nline\"", out));
    MDMS_CHECK_EQ_INT(out.GetSize(), 2);
}

MDMS_TEST(Csv, FileRoundTrip)
{
    CString strPath = CMdmsUtil::CombinePath(CMdmsUtil::GetModuleDirectory(), "csvtest.tmp");
    CCsvWriter wr;
    CCsvReader rd;
    CStringArray row;

    MDMS_CHECK(wr.Open(strPath));
    MDMS_CHECK(wr.WriteRow2("k1", "multi,part"));
    MDMS_CHECK(wr.WriteRow2("k2", "v2"));
    wr.Close();
    MDMS_CHECK(rd.Open(strPath));
    MDMS_CHECK(rd.ReadRow(row));
    MDMS_CHECK_EQ_STR(row[1], "multi,part");
    MDMS_CHECK(rd.ReadRow(row));
    MDMS_CHECK_EQ_STR(row[0], "k2");
    MDMS_CHECK(!rd.ReadRow(row));
    rd.Close();
    DeleteFile(strPath);
}

// ------------------------------------------------------------------ config / logger
MDMS_TEST(Config, ParseLine)
{
    CString k;
    CString v;

    MDMS_CHECK(CMdmsConfig::ParseLine("  Profile = JET ", k, v));
    MDMS_CHECK_EQ_STR(k, "Profile");
    MDMS_CHECK_EQ_STR(v, "JET");
    MDMS_CHECK(!CMdmsConfig::ParseLine("; comment", k, v));
    MDMS_CHECK(!CMdmsConfig::ParseLine("[Section]", k, v));
    MDMS_CHECK(!CMdmsConfig::ParseLine("=novalue", k, v));
}

MDMS_TEST(Logger, FormatLineLayout)
{
    COleDateTime dt(2001, 9, 14, 9, 12, 44);
    CString s = CLogger::FormatLine(dt, MDMS_LOG_INFO, 0x0F2C, "clerk1@WH01", "Auth", "Login ok");

    MDMS_CHECK_EQ_STR(s, "2001-09-14 09:12:44 [INFO ] [T0F2C] [clerk1@WH01] Auth - Login ok");
    MDMS_CHECK_EQ_INT(CLogger::ParseLevel("warn", MDMS_LOG_DEBUG), MDMS_LOG_WARN);
    MDMS_CHECK_EQ_INT(CLogger::ParseLevel("bogus", MDMS_LOG_ERROR), MDMS_LOG_ERROR);
}

// ------------------------------------------------------------------ entities / exceptions / hub
MDMS_TEST(Entities, OrderRecalculate)
{
    COrderEntity order;
    COrderLineEntity* a = order.AddLine();
    COrderLineEntity* b = order.AddLine();

    a->dQty = 10;
    a->curUnitPrice = CMdmsUtil::MoneyFromDouble(5.00);
    a->dDiscountPct = 0.10;
    a->dTaxRate = 0.0725;
    b->dQty = 3;
    b->curUnitPrice = CMdmsUtil::MoneyFromDouble(2.50);
    b->dTaxRate = 0.0;
    order.Recalculate();
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(a->curLineTotal), "45.00");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(order.curSubTotal), "52.50");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(order.curTaxTotal), "3.26");
    MDMS_CHECK_EQ_STR(CMdmsUtil::FormatMoney(order.curTotal), "55.76");
    MDMS_CHECK_EQ_INT(b->nLineNo, 2);
}

MDMS_TEST(Entities, ResetRestoresDefaults)
{
    CCustomerEntity c;

    c.strName = "x";
    c.lCustomerId = 9;
    c.Reset();
    MDMS_CHECK(c.IsNew());
    MDMS_CHECK_EQ_STR(c.strStatus, "ACTIVE");
    MDMS_CHECK_EQ_STR(c.strBillCountry, "US");
}

MDMS_TEST(Exceptions, DescribeAndKind)
{
    CException* pEx = new CSecurityException(MDMS_E_ACCESS_DENIED, "Denied", "ORD_ALLOCATE");

    MDMS_CHECK(pEx->IsKindOf(RUNTIME_CLASS(CMdmsException)));
    MDMS_CHECK(!pEx->IsKindOf(RUNTIME_CLASS(CDataException)));
    MDMS_CHECK_EQ_STR(CMdmsException::DescribeAny(pEx), "[3001] Denied (ORD_ALLOCATE)");
    pEx->Delete();
}

MDMS_TEST(Hub, SubscribePublishUnsubscribe)
{
    CEventHub* hub = CEventHub::Instance();
    HWND hDesktop = ::GetDesktopWindow();
    int nBefore = hub->GetSubscriptionCount();

    hub->Subscribe(hDesktop, MDMS_EV_STOCK_CHANGED);
    hub->Subscribe(hDesktop, MDMS_EV_STOCK_CHANGED);
    MDMS_CHECK_EQ_INT(hub->GetSubscriptionCount(), nBefore + 1);
    MDMS_CHECK(hub->IsSubscribed(hDesktop, MDMS_EV_STOCK_CHANGED));
    MDMS_CHECK_EQ_INT(hub->Publish(MDMS_EV_ORDER_CHANGED, 1), 0);
    hub->Unsubscribe(hDesktop);
    MDMS_CHECK_EQ_INT(hub->GetSubscriptionCount(), nBefore);
}
