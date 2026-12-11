// MdmsCommon.cpp : MFC extension DLL initialisation (VC6 AppWizard pattern).
//
#include "stdafx.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static AFX_EXTENSION_MODULE MdmsCommonDLL = { NULL, NULL };

extern "C" int APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    UNREFERENCED_PARAMETER(lpReserved);

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        TRACE0("MDMSCOMMON.DLL Initializing!\n");
        if (!AfxInitExtensionModule(MdmsCommonDLL, hInstance))
            return 0;
        // Inserts this DLL into the resource chain of the host application.
        new CDynLinkLibrary(MdmsCommonDLL);
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        TRACE0("MDMSCOMMON.DLL Terminating!\n");
        AfxTermExtensionModule(MdmsCommonDLL);
    }
    return 1;
}
