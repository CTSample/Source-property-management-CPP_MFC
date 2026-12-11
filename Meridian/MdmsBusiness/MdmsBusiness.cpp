// MdmsBusiness.cpp : MFC extension DLL initialisation for the business tier.
//
#include "stdafx.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static AFX_EXTENSION_MODULE MdmsBusinessDLL = { NULL, NULL };

extern "C" int APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    UNREFERENCED_PARAMETER(lpReserved);

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        TRACE0("MDMSBUSINESS.DLL Initializing!\n");
        if (!AfxInitExtensionModule(MdmsBusinessDLL, hInstance))
            return 0;
        new CDynLinkLibrary(MdmsBusinessDLL);
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        TRACE0("MDMSBUSINESS.DLL Terminating!\n");
        AfxTermExtensionModule(MdmsBusinessDLL);
    }
    return 1;
}
