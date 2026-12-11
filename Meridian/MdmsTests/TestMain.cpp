// TestMain.cpp : console test runner (MFC initialised with AfxWinInit so CString/COleCurrency work).
//
// Usage:  MdmsTests.exe [group-filter] [/db]
//   /db   also run tests that need a seeded database (config\MeridianDMS.ini, Jet profile by default)
//
#include "stdafx.h"
#include <stdio.h>
#include "TestFramework.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CTestRegistry* g_pRegistry = NULL;

CTestRegistry::CTestRegistry()
{
    m_nCount = 0;
    m_nCurrentFailures = 0;
}

CTestRegistry* CTestRegistry::Instance()
{
    if (g_pRegistry == NULL)
        g_pRegistry = new CTestRegistry;
    return g_pRegistry;
}

void CTestRegistry::Register(const char* pszGroup, const char* pszName, PFN_MDMS_TEST pfn, BOOL bNeedsDatabase)
{
    if (m_nCount >= MAX_TESTS)
        return;
    m_tests[m_nCount].pszGroup = pszGroup;
    m_tests[m_nCount].pszName = pszName;
    m_tests[m_nCount].pfn = pfn;
    m_tests[m_nCount].bNeedsDatabase = bNeedsDatabase;
    m_nCount++;
}

void CTestRegistry::ReportFailure(const char* pszFile, int nLine, const char* pszExpr, const char* pszDetail)
{
    m_nCurrentFailures++;
    printf("      FAIL %s(%d): %s %s\n", pszFile, nLine, pszExpr, pszDetail);
}

int CTestRegistry::RunAll(const char* pszFilter, BOOL bIncludeDatabase)
{
    int nRun = 0;
    int nPassed = 0;
    int nFailed = 0;
    int nSkipped = 0;
    int i;

    for (i = 0; i < m_nCount; i++)
    {
        STestCase& tc = m_tests[i];

        if (pszFilter != NULL && pszFilter[0] != '\0' && lstrcmpi(pszFilter, tc.pszGroup) != 0)
            continue;
        if (tc.bNeedsDatabase && !bIncludeDatabase)
        {
            nSkipped++;
            continue;
        }
        m_nCurrentFailures = 0;
        nRun++;
        try
        {
            tc.pfn();
        }
        catch (STestAbort)
        {
        }
        catch (CException* e)
        {
            TCHAR szMsg[256];
            szMsg[0] = '\0';
            e->GetErrorMessage(szMsg, sizeof(szMsg));
            e->Delete();
            printf("      FAIL unexpected exception: %s\n", szMsg);
            m_nCurrentFailures++;
        }
        if (m_nCurrentFailures == 0)
        {
            nPassed++;
            printf("  ok    %s.%s\n", tc.pszGroup, tc.pszName);
        }
        else
        {
            nFailed++;
            printf("  FAIL  %s.%s\n", tc.pszGroup, tc.pszName);
        }
    }
    printf("\n%d run, %d passed, %d failed, %d skipped (database tests)\n", nRun, nPassed, nFailed, nSkipped);
    return nFailed;
}

int main(int argc, char* argv[])
{
    const char* pszFilter = "";
    BOOL bDb = FALSE;
    int nFailed;
    int i;

    if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
    {
        printf("MFC initialisation failed\n");
        return 2;
    }
    for (i = 1; i < argc; i++)
    {
        if (lstrcmpi(argv[i], "/db") == 0)
            bDb = TRUE;
        else
            pszFilter = argv[i];
    }
    printf("Meridian DMS test run (%d registered tests)\n\n", CTestRegistry::Instance()->GetCount());
    nFailed = CTestRegistry::Instance()->RunAll(pszFilter, bDb);
    return nFailed == 0 ? 0 : 1;
}
