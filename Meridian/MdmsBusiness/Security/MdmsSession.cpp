// MdmsSession.cpp : implementation of CMdmsSession.
//
#include "stdafx.h"
#include "Security/MdmsSession.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCriticalSection g_csSession;
static CMdmsSession*    g_pSession = NULL;

CMdmsSession::CMdmsSession()
{
    m_bLoggedIn = FALSE;
    m_dwLastActivity = GetTickCount();
}

CMdmsSession* CMdmsSession::Instance()
{
    CSingleLock lock(&g_csSession, TRUE);

    if (g_pSession == NULL)
        g_pSession = new CMdmsSession;
    return g_pSession;
}

void CMdmsSession::ClearPermissions()
{
    m_perms.RemoveAll();
}

void CMdmsSession::Begin(const CUserEntity& user, const CStringArray& permissions, LPCTSTR pszWarehouseCode, LPCTSTR pszWorkstation)
{
    CSingleLock lock(&m_cs, TRUE);
    int i;

    ClearPermissions();
    m_user = user;
    for (i = 0; i < permissions.GetSize(); i++)
        m_perms.SetAt(CMdmsUtil::Upper(permissions.GetAt(i)), (void*)1);
    m_strWarehouseCode = (pszWarehouseCode != NULL) ? pszWarehouseCode : _T("");
    m_strWorkstation = (pszWorkstation != NULL) ? pszWorkstation : _T("");
    m_dtLogin = COleDateTime::GetCurrentTime();
    m_dwLastActivity = GetTickCount();
    m_bLoggedIn = TRUE;
}

void CMdmsSession::End()
{
    CSingleLock lock(&m_cs, TRUE);

    ClearPermissions();
    m_user.Reset();
    m_bLoggedIn = FALSE;
}

BOOL CMdmsSession::IsLoggedIn() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_bLoggedIn;
}

BOOL CMdmsSession::HasPermission(LPCTSTR pszPermission) const
{
    CSingleLock lock(&m_cs, TRUE);
    void* pDummy = NULL;

    if (!m_bLoggedIn || pszPermission == NULL)
        return FALSE;
    return m_perms.Lookup(CMdmsUtil::Upper(pszPermission), pDummy);
}

BOOL CMdmsSession::HasRole(LPCTSTR pszRole) const
{
    CSingleLock lock(&m_cs, TRUE);
    int i;

    for (i = 0; i < m_user.roles.GetSize(); i++)
    {
        if (CMdmsUtil::EqualsNoCase(m_user.roles.GetAt(i), pszRole))
            return TRUE;
    }
    return FALSE;
}

int CMdmsSession::GetPermissionCount() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_perms.GetCount();
}

CString CMdmsSession::GetUserName() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_user.strUserName;
}

long CMdmsSession::GetUserId() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_user.lUserId;
}

CString CMdmsSession::GetFullName() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_user.strFullName;
}

long CMdmsSession::GetWarehouseId() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_user.lDefaultWarehouseId;
}

CString CMdmsSession::GetWarehouseCode() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_strWarehouseCode;
}

CString CMdmsSession::GetWorkstation() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_strWorkstation;
}

COleDateTime CMdmsSession::GetLoginTime() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_dtLogin;
}

void CMdmsSession::Touch()
{
    m_dwLastActivity = GetTickCount();
}

long CMdmsSession::GetIdleSeconds() const
{
    return (long)((GetTickCount() - m_dwLastActivity) / 1000);
}

CString CMdmsSession::GetRolesText() const
{
    CSingleLock lock(&m_cs, TRUE);
    CString str;
    int i;

    for (i = 0; i < m_user.roles.GetSize(); i++)
    {
        if (i > 0)
            str += _T(", ");
        str += m_user.roles.GetAt(i);
    }
    return str;
}
