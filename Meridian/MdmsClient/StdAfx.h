// stdafx.h : include file for standard system include files, MFC 4.2 / VC6 style.
//
#if !defined(AFX_STDAFX_MDMSCLIENT_H__INCLUDED_)
#define AFX_STDAFX_MDMSCLIENT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN        // Exclude rarely-used stuff from Windows headers
#ifndef WINVER
#define WINVER 0x0500       // Windows 2000 level API
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0500
#endif
#ifndef _WIN32_IE
#define _WIN32_IE 0x0501
#endif

#include <afxwin.h>         // MFC core and standard components
#include <afxtempl.h>       // MFC template collections
#include <afxmt.h>          // MFC multithreading (CCriticalSection, CEvent)
#include <afxdisp.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcview.h>
#include <afxdtctl.h>
#include <afxole.h>
#include <afxdlgs.h>
#include <afxpriv.h>

#include "MdmsCommon/Compat2001.h"

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_MDMSCLIENT_H__INCLUDED_)
