// Compat2001.h - compiler/library compatibility shims for Meridian DMS.
//
// The sources are authored for Visual C++ 6.0 SP5 / MFC 4.2 (MSC_VER 1200).
// This header lets the same unchanged files also compile with a current
// Visual Studio toolset (compatibility build profile, see docs/architecture.md).
//
#if !defined(MDMS_COMPAT2001_H__INCLUDED_)
#define MDMS_COMPAT2001_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// ---------------------------------------------------------------------------
// Pointer-sized integer typedefs (UINT_PTR / DWORD_PTR did not exist in VC6).
// ---------------------------------------------------------------------------
#if defined(_MFC_VER) && (_MFC_VER < 0x0700)
typedef UINT  UINT_PTR_COMPAT;
typedef DWORD DWORD_PTR_COMPAT;
#else
typedef UINT_PTR  UINT_PTR_COMPAT;
typedef DWORD_PTR DWORD_PTR_COMPAT;
#endif

// ---------------------------------------------------------------------------
// Per-DLL import/export macros.  Each DLL project defines MDMS_BUILD_<NAME>
// (see the .dsp), so a DLL exports its own classes and imports the classes of
// the DLLs below it.  AFX_EXT_CLASS is deliberately not used for this, because
// it would export every class from every extension DLL.
// ---------------------------------------------------------------------------
#ifdef MDMS_BUILD_MDMSCOMMON
#define MDMSCOMMON_API   __declspec(dllexport)
#else
#define MDMSCOMMON_API   __declspec(dllimport)
#endif

#ifdef MDMS_BUILD_MDMSDATA
#define MDMSDATA_API     __declspec(dllexport)
#else
#define MDMSDATA_API     __declspec(dllimport)
#endif

#ifdef MDMS_BUILD_MDMSBUSINESS
#define MDMSBUSINESS_API __declspec(dllexport)
#else
#define MDMSBUSINESS_API __declspec(dllimport)
#endif

// ---------------------------------------------------------------------------
// Product constants shared by every module.
// ---------------------------------------------------------------------------
#define MDMS_PRODUCT_NAME     _T("Meridian DMS")
#define MDMS_COMPANY_NAME     _T("Meridian Supply")
#define MDMS_VERSION_STRING   _T("3.2.0.410")
#define MDMS_DSN_NAME         _T("MeridianDMS")

// CException::GetErrorMessage became a const member function after VC6.
#if defined(_MSC_VER) && (_MSC_VER >= 1300)
#define MDMS_EXC_CONST const
#else
#define MDMS_EXC_CONST
#endif

// Exported classes hold MFC collection members by design (private, never used across the DLL boundary).
#pragma warning(disable:4251)

// Disable the VC6 "identifier was truncated to 255 characters" warning that the
// template-heavy MFC collection typedefs trigger in debug information.
#pragma warning(disable:4786)

#endif // !defined(MDMS_COMPAT2001_H__INCLUDED_)
