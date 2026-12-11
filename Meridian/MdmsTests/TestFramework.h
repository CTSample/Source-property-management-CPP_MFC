// TestFramework.h : tiny self-registering unit-test framework (no external dependency, VC6 compatible).
//
//   MDMS_TEST(Group, Name) { MDMS_CHECK(expr); MDMS_CHECK_EQ_STR(a, b); }
//
// A failed check records the file/line and aborts the current test only.  Output format and exit code are
// documented in docs/test-plan.md: exit code 0 = all passed, 1 = failures.
//
#if !defined(MDMS_TESTFRAMEWORK_H__INCLUDED_)
#define MDMS_TESTFRAMEWORK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef void (*PFN_MDMS_TEST)();

struct STestCase
{
    const char*   pszGroup;
    const char*   pszName;
    PFN_MDMS_TEST pfn;
    BOOL          bNeedsDatabase;
};

class CTestRegistry
{
public:
    static CTestRegistry* Instance();
    void Register(const char* pszGroup, const char* pszName, PFN_MDMS_TEST pfn, BOOL bNeedsDatabase);
    // Runs every test whose group matches pszFilter ("" = all); returns number of failures.
    int  RunAll(const char* pszFilter, BOOL bIncludeDatabase);
    void ReportFailure(const char* pszFile, int nLine, const char* pszExpr, const char* pszDetail);

    int  GetCount() const { return m_nCount; }

private:
    CTestRegistry();
    enum { MAX_TESTS = 512 };
    STestCase m_tests[MAX_TESTS];
    int       m_nCount;
    int       m_nCurrentFailures;
};

// Thrown (as a pointer to this POD) by a failed check to leave the test body.
struct STestAbort
{
    int nDummy;
};

class CTestRegistrar
{
public:
    CTestRegistrar(const char* pszGroup, const char* pszName, PFN_MDMS_TEST pfn, BOOL bNeedsDatabase)
    {
        CTestRegistry::Instance()->Register(pszGroup, pszName, pfn, bNeedsDatabase);
    }
};

#define MDMS_TEST(group, name) \
    static void Test_##group##_##name(); \
    static CTestRegistrar g_reg_##group##_##name(#group, #name, Test_##group##_##name, FALSE); \
    static void Test_##group##_##name()

#define MDMS_DB_TEST(group, name) \
    static void Test_##group##_##name(); \
    static CTestRegistrar g_reg_##group##_##name(#group, #name, Test_##group##_##name, TRUE); \
    static void Test_##group##_##name()

#define MDMS_FAIL(expr, detail) \
    do { CTestRegistry::Instance()->ReportFailure(__FILE__, __LINE__, expr, detail); STestAbort ab; ab.nDummy = 0; throw ab; } while (0)

#define MDMS_CHECK(cond) \
    do { if (!(cond)) MDMS_FAIL(#cond, ""); } while (0)

#define MDMS_CHECK_EQ_INT(a, b) \
    do { long la__ = (long)(a); long lb__ = (long)(b); if (la__ != lb__) { char sz__[128]; \
         wsprintf(sz__, "%ld != %ld", la__, lb__); MDMS_FAIL(#a " == " #b, sz__); } } while (0)

#define MDMS_CHECK_EQ_STR(a, b) \
    do { CString sa__(a); CString sb__(b); if (sa__ != sb__) { CString sd__ = "'" + sa__ + "' != '" + sb__ + "'"; \
         MDMS_FAIL(#a " == " #b, (LPCTSTR)sd__); } } while (0)

#define MDMS_CHECK_NEAR(a, b, eps) \
    do { double da__ = (double)(a); double db__ = (double)(b); double dd__ = da__ - db__; if (dd__ < 0) dd__ = -dd__; \
         if (dd__ > (eps)) { char sz__[128]; sprintf(sz__, "%.6f != %.6f", da__, db__); MDMS_FAIL(#a " ~= " #b, sz__); } } while (0)

// Checks that the statement throws an MFC exception of the given runtime class; deletes it.
#define MDMS_CHECK_THROWS(stmt, rtclass) \
    do { BOOL bThrown__ = FALSE; try { stmt; } catch (CException* pe__) { \
             bThrown__ = pe__->IsKindOf(RUNTIME_CLASS(rtclass)); pe__->Delete(); } \
         if (!bThrown__) MDMS_FAIL(#stmt " throws " #rtclass, "no matching exception"); } while (0)

#endif // !defined(MDMS_TESTFRAMEWORK_H__INCLUDED_)
