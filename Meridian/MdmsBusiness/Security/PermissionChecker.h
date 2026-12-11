// PermissionChecker.h : business-tier authorisation (the UI mirrors it with ON_UPDATE_COMMAND_UI).
//
#if !defined(MDMS_PERMISSIONCHECKER_H__INCLUDED_)
#define MDMS_PERMISSIONCHECKER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class MDMSBUSINESS_API CPermissionChecker
{
public:
    // True when the current session holds the permission.
    static BOOL Has(LPCTSTR pszPermission);

    // Throws CSecurityException(MDMS_E_ACCESS_DENIED) when the permission is missing or nobody is logged in.
    static void Require(LPCTSTR pszPermission);

    // Throws unless the session holds at least one of the comma-separated permissions.
    static void RequireAny(LPCTSTR pszPermissionList);
};

#endif // !defined(MDMS_PERMISSIONCHECKER_H__INCLUDED_)
