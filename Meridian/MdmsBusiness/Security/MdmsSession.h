// MdmsSession.h : the logged-in user, roles and permission set of this process (one per client process).
//
#if !defined(MDMS_MDMSSESSION_H__INCLUDED_)
#define MDMS_MDMSSESSION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsCommon/Domain/Entities.h"

class MDMSBUSINESS_API CMdmsSession
{
public:
    static CMdmsSession* Instance();

    void    Begin(const CUserEntity& user, const CStringArray& permissions, LPCTSTR pszWarehouseCode, LPCTSTR pszWorkstation);
    void    End();
    BOOL    IsLoggedIn() const;
    BOOL    HasPermission(LPCTSTR pszPermission) const;
    BOOL    HasRole(LPCTSTR pszRole) const;
    int     GetPermissionCount() const;

    CString GetUserName() const;
    long    GetUserId() const;
    CString GetFullName() const;
    CString GetRolesText() const;                 // "ORDER_CLERK, AUDITOR"
    long    GetWarehouseId() const;
    CString GetWarehouseCode() const;
    CString GetWorkstation() const;
    COleDateTime GetLoginTime() const;

    // Idle tracking: UI calls Touch() on input; the main frame timer compares GetIdleSeconds() with the limit.
    void    Touch();
    long    GetIdleSeconds() const;

protected:
    CMdmsSession();
    CMdmsSession(const CMdmsSession&);         // not copyable (holds a critical section)
    CMdmsSession& operator=(const CMdmsSession&);
    void ClearPermissions();

    mutable CCriticalSection m_cs;
    CUserEntity   m_user;
    CMapStringToPtr m_perms;
    CString       m_strWarehouseCode;
    CString       m_strWorkstation;
    COleDateTime  m_dtLogin;
    DWORD         m_dwLastActivity;
    BOOL          m_bLoggedIn;
};

#endif // !defined(MDMS_MDMSSESSION_H__INCLUDED_)
