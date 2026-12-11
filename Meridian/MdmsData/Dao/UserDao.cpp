// UserDao.cpp : implementation of CUserDao.
//
#include "stdafx.h"
#include "Dao/UserDao.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const TCHAR* const CUserDao::SELECT_USER =
    _T("SELECT UserId, UserName, FullName, Email, MustChange, IsActive, IsLocked, FailedLogins, DefaultWarehouseId FROM APP_USER ");

void CUserDao::FillUser(CDbResult& rs, CUserEntity& user)
{
    user.Reset();
    user.lUserId = rs.GetLong(0);
    user.strUserName = rs.GetString(1);
    user.strFullName = rs.GetString(2);
    user.strEmail = rs.GetString(3);
    user.bMustChange = rs.GetBool(4);
    user.bActive = rs.GetBool(5);
    user.bLocked = rs.GetBool(6);
    user.nFailedLogins = rs.GetLong(7);
    user.lDefaultWarehouseId = rs.GetLong(8);
}

BOOL CUserDao::FindByName(LPCTSTR pszUserName, CUserEntity& user)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE UserName = %s"), SELECT_USER, (LPCTSTR)CMdmsUtil::QuoteSql(pszUserName));
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillUser(rs, user);
    rs.Close();
    LoadRoles(user.lUserId, user.roles);
    return TRUE;
}

BOOL CUserDao::FindById(long lUserId, CUserEntity& user)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE UserId = %ld"), SELECT_USER, lUserId);
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillUser(rs, user);
    rs.Close();
    LoadRoles(user.lUserId, user.roles);
    return TRUE;
}

BOOL CUserDao::GetCredentials(LPCTSTR pszUserName, SUserCredentials& cred)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("SELECT UserId, PasswordSalt, PasswordHash, IsActive, IsLocked, FailedLogins, MustChange ")
                  _T("FROM APP_USER WHERE UserName = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszUserName));
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    cred.lUserId = rs.GetLong(0);
    cred.strSalt = rs.GetString(1);
    cred.strHash = rs.GetString(2);
    cred.bActive = rs.GetBool(3);
    cred.bLocked = rs.GetBool(4);
    cred.nFailedLogins = rs.GetLong(5);
    cred.bMustChange = rs.GetBool(6);
    return TRUE;
}

void CUserDao::LoadRoles(long lUserId, CStringArray& roles)
{
    CDbResult rs(m_pConn);
    CString strSql;

    roles.RemoveAll();
    strSql.Format(_T("SELECT r.RoleCode FROM USER_ROLE ur INNER JOIN APP_ROLE r ON ur.RoleId = r.RoleId ")
                  _T("WHERE ur.UserId = %ld ORDER BY r.RoleCode"), lUserId);
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        roles.Add(rs.GetString(0));
        rs.MoveNext();
    }
}

void CUserDao::LoadPermissions(long lUserId, CStringArray& permissions)
{
    CDbResult rs(m_pConn);
    CString strSql;

    permissions.RemoveAll();
    strSql.Format(_T("SELECT DISTINCT rp.PermissionCode FROM (USER_ROLE ur INNER JOIN ROLE_PERMISSION rp ")
                  _T("ON ur.RoleId = rp.RoleId) WHERE ur.UserId = %ld ORDER BY rp.PermissionCode"), lUserId);
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        permissions.Add(rs.GetString(0));
        rs.MoveNext();
    }
}

int CUserDao::ListAll(CTypedPtrArray<CPtrArray, CUserEntity*>& users)
{
    CDbResult rs(m_pConn);
    CString strSql;
    int i;

    strSql.Format(_T("%sORDER BY UserName"), SELECT_USER);
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        CUserEntity* pUser = new CUserEntity;
        FillUser(rs, *pUser);
        users.Add(pUser);
        rs.MoveNext();
    }
    rs.Close();
    for (i = 0; i < users.GetSize(); i++)
        LoadRoles(users[i]->lUserId, users[i]->roles);
    return users.GetSize();
}

long CUserDao::Insert(const CUserEntity& user, LPCTSTR pszSalt, LPCTSTR pszHash, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("INSERT INTO APP_USER (UserName, FullName, Email, PasswordSalt, PasswordHash, MustChange, IsActive, ")
                  _T("IsLocked, FailedLogins, LastLogin, DefaultWarehouseId, CreatedAt, CreatedBy, UpdatedAt, UpdatedBy) ")
                  _T("VALUES (%s, %s, %s, %s, %s, %s, %s, %s, 0, NULL, %ld, %s)"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(user.strUserName), (LPCTSTR)CMdmsUtil::QuoteSql(user.strFullName),
                  (LPCTSTR)CMdmsUtil::QuoteSql(user.strEmail), (LPCTSTR)CMdmsUtil::QuoteSql(pszSalt),
                  (LPCTSTR)CMdmsUtil::QuoteSql(pszHash), (LPCTSTR)D().BoolLiteral(user.bMustChange),
                  (LPCTSTR)D().BoolLiteral(user.bActive), (LPCTSTR)D().BoolLiteral(user.bLocked),
                  user.lDefaultWarehouseId, (LPCTSTR)AuditInsertValues(pszActor));
    return m_pConn->InsertGetId(strSql);
}

void CUserDao::Update(const CUserEntity& user, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("UPDATE APP_USER SET FullName = %s, Email = %s, MustChange = %s, IsActive = %s, IsLocked = %s, ")
                  _T("DefaultWarehouseId = %ld, %s WHERE UserId = %ld"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(user.strFullName), (LPCTSTR)CMdmsUtil::QuoteSql(user.strEmail),
                  (LPCTSTR)D().BoolLiteral(user.bMustChange), (LPCTSTR)D().BoolLiteral(user.bActive),
                  (LPCTSTR)D().BoolLiteral(user.bLocked), user.lDefaultWarehouseId, (LPCTSTR)AuditUpdateSet(pszActor),
                  user.lUserId);
    m_pConn->Execute(strSql);
}

void CUserDao::SetPassword(long lUserId, LPCTSTR pszSalt, LPCTSTR pszHash, BOOL bMustChange, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("UPDATE APP_USER SET PasswordSalt = %s, PasswordHash = %s, MustChange = %s, FailedLogins = 0, %s ")
                  _T("WHERE UserId = %ld"), (LPCTSTR)CMdmsUtil::QuoteSql(pszSalt), (LPCTSTR)CMdmsUtil::QuoteSql(pszHash),
                  (LPCTSTR)D().BoolLiteral(bMustChange), (LPCTSTR)AuditUpdateSet(pszActor), lUserId);
    m_pConn->Execute(strSql);
}

void CUserDao::RecordSuccess(long lUserId)
{
    CString strSql;

    strSql.Format(_T("UPDATE APP_USER SET FailedLogins = 0, LastLogin = %s WHERE UserId = %ld"),
                  (LPCTSTR)D().NowExpr(), lUserId);
    m_pConn->Execute(strSql);
}

int CUserDao::RecordFailure(long lUserId)
{
    CString strSql;

    strSql.Format(_T("UPDATE APP_USER SET FailedLogins = FailedLogins + 1 WHERE UserId = %ld"), lUserId);
    m_pConn->Execute(strSql);
    strSql.Format(_T("SELECT FailedLogins FROM APP_USER WHERE UserId = %ld"), lUserId);
    return (int)m_pConn->QueryLong(strSql, 0);
}

void CUserDao::SetLocked(long lUserId, BOOL bLocked)
{
    CString strSql;

    if (bLocked)
        strSql.Format(_T("UPDATE APP_USER SET IsLocked = %s WHERE UserId = %ld"), (LPCTSTR)D().BoolLiteral(TRUE), lUserId);
    else
        strSql.Format(_T("UPDATE APP_USER SET IsLocked = %s, FailedLogins = 0 WHERE UserId = %ld"),
                      (LPCTSTR)D().BoolLiteral(FALSE), lUserId);
    m_pConn->Execute(strSql);
}

void CUserDao::AssignRole(long lUserId, LPCTSTR pszRoleCode)
{
    CString strSql;
    long lRoleId;

    strSql.Format(_T("SELECT RoleId FROM APP_ROLE WHERE RoleCode = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszRoleCode));
    lRoleId = m_pConn->QueryLong(strSql, 0);
    if (lRoleId == 0)
        throw new CDataException(MDMS_E_NOT_FOUND, _T("Unknown role"), pszRoleCode, 0);
    strSql.Format(_T("SELECT UserRoleId FROM USER_ROLE WHERE UserId = %ld AND RoleId = %ld"), lUserId, lRoleId);
    if (m_pConn->Exists(strSql))
        return;
    strSql.Format(_T("INSERT INTO USER_ROLE (UserId, RoleId) VALUES (%ld, %ld)"), lUserId, lRoleId);
    m_pConn->Execute(strSql);
}

void CUserDao::ClearRoles(long lUserId)
{
    CString strSql;

    strSql.Format(_T("DELETE FROM USER_ROLE WHERE UserId = %ld"), lUserId);
    m_pConn->Execute(strSql);
}

int CUserDao::CountActiveInRole(LPCTSTR pszRoleCode)
{
    CString strSql;

    strSql.Format(_T("SELECT COUNT(*) FROM (USER_ROLE ur INNER JOIN APP_ROLE r ON ur.RoleId = r.RoleId) ")
                  _T("INNER JOIN APP_USER u ON ur.UserId = u.UserId WHERE r.RoleCode = %s AND u.IsActive = %s ")
                  _T("AND u.IsLocked = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszRoleCode),
                  (LPCTSTR)D().BoolLiteral(TRUE), (LPCTSTR)D().BoolLiteral(FALSE));
    return (int)m_pConn->QueryLong(strSql, 0);
}

void CUserDao::AddLoginHistory(LPCTSTR pszUserName, BOOL bSuccess, LPCTSTR pszWorkstation)
{
    CString strSql;

    strSql.Format(_T("INSERT INTO LOGIN_HISTORY (UserName, AttemptedAt, Success, Workstation) VALUES (%s, %s, %s, %s)"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszUserName, 20)), (LPCTSTR)D().NowExpr(),
                  (LPCTSTR)D().BoolLiteral(bSuccess), (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszWorkstation, 20)));
    m_pConn->Execute(strSql);
}

int CUserDao::ListRoleCodes(CStringArray& codes)
{
    CDbResult rs(m_pConn);

    codes.RemoveAll();
    rs.Open(_T("SELECT RoleCode FROM APP_ROLE ORDER BY RoleCode"));
    while (!rs.IsEof())
    {
        codes.Add(rs.GetString(0));
        rs.MoveNext();
    }
    return codes.GetSize();
}

int CUserDao::GetRolePermissions(LPCTSTR pszRoleCode, CStringArray& permissions)
{
    CDbResult rs(m_pConn);
    CString strSql;

    permissions.RemoveAll();
    strSql.Format(_T("SELECT rp.PermissionCode FROM ROLE_PERMISSION rp INNER JOIN APP_ROLE r ON rp.RoleId = r.RoleId ")
                  _T("WHERE r.RoleCode = %s ORDER BY rp.PermissionCode"), (LPCTSTR)CMdmsUtil::QuoteSql(pszRoleCode));
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        permissions.Add(rs.GetString(0));
        rs.MoveNext();
    }
    return permissions.GetSize();
}

void CUserDao::SetRolePermissions(LPCTSTR pszRoleCode, const CStringArray& permissions)
{
    CDbTransaction tx(m_pConn);
    CString strSql;
    long lRoleId;
    int i;

    strSql.Format(_T("SELECT RoleId FROM APP_ROLE WHERE RoleCode = %s"), (LPCTSTR)CMdmsUtil::QuoteSql(pszRoleCode));
    lRoleId = m_pConn->QueryLong(strSql, 0);
    if (lRoleId == 0)
        throw new CDataException(MDMS_E_NOT_FOUND, _T("Unknown role"), pszRoleCode, 0);
    strSql.Format(_T("DELETE FROM ROLE_PERMISSION WHERE RoleId = %ld"), lRoleId);
    m_pConn->Execute(strSql);
    for (i = 0; i < permissions.GetSize(); i++)
    {
        strSql.Format(_T("INSERT INTO ROLE_PERMISSION (RoleId, PermissionCode) VALUES (%ld, %s)"), lRoleId,
                      (LPCTSTR)CMdmsUtil::QuoteSql(permissions.GetAt(i)));
        m_pConn->Execute(strSql);
    }
    tx.Commit();
}
