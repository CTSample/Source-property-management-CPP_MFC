// MdmsData.cpp : MFC extension DLL initialisation for the data-access tier.
//
#include "stdafx.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static AFX_EXTENSION_MODULE MdmsDataDLL = { NULL, NULL };

extern "C" int APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    UNREFERENCED_PARAMETER(lpReserved);

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        TRACE0("MDMSDATA.DLL Initializing!\n");
        if (!AfxInitExtensionModule(MdmsDataDLL, hInstance))
            return 0;
        new CDynLinkLibrary(MdmsDataDLL);
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        TRACE0("MDMSDATA.DLL Terminating!\n");
        AfxTermExtensionModule(MdmsDataDLL);
    }
    return 1;
}
