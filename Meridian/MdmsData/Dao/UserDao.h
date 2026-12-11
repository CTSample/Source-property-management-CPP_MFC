// UserDao.h : APP_USER, USER_ROLE, ROLE_PERMISSION and LOGIN_HISTORY access.
//
#if !defined(MDMS_USERDAO_H__INCLUDED_)
#define MDMS_USERDAO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Dao/DaoBase.h"
#include "MdmsCommon/Domain/Entities.h"

// Credential record: kept separate from CUserEntity so hashes never travel with the UI-facing object.
struct SUserCredentials
{
    long    lUserId;
    CString strSalt;
    CString strHash;
    BOOL    bActive;
    BOOL    bLocked;
    int     nFailedLogins;
    BOOL    bMustChange;
};

class MDMSDATA_API CUserDao : public CDaoBase
{
public:
    CUserDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    BOOL FindByName(LPCTSTR pszUserName, CUserEntity& user);
    BOOL GetCredentials(LPCTSTR pszUserName, SUserCredentials& cred);
    BOOL FindById(long lUserId, CUserEntity& user);
    void LoadRoles(long lUserId, CStringArray& roles);
    void LoadPermissions(long lUserId, CStringArray& permissions);
    int  ListAll(CTypedPtrArray<CPtrArray, CUserEntity*>& users);     // caller deletes elements

    long Insert(const CUserEntity& user, LPCTSTR pszSalt, LPCTSTR pszHash, LPCTSTR pszActor);
    void Update(const CUserEntity& user, LPCTSTR pszActor);
    void SetPassword(long lUserId, LPCTSTR pszSalt, LPCTSTR pszHash, BOOL bMustChange, LPCTSTR pszActor);
    void RecordSuccess(long lUserId);                                 // clears failures, stamps LastLogin
    int  RecordFailure(long lUserId);                                 // returns the new failure count
    void SetLocked(long lUserId, BOOL bLocked);
    void AssignRole(long lUserId, LPCTSTR pszRoleCode);
    void ClearRoles(long lUserId);
    int  CountActiveInRole(LPCTSTR pszRoleCode);
    void AddLoginHistory(LPCTSTR pszUserName, BOOL bSuccess, LPCTSTR pszWorkstation);

    // Role administration
    int  ListRoleCodes(CStringArray& codes);
    void SetRolePermissions(LPCTSTR pszRoleCode, const CStringArray& permissions);
    int  GetRolePermissions(LPCTSTR pszRoleCode, CStringArray& permissions);

private:
    static const TCHAR* const SELECT_USER;
    void FillUser(CDbResult& rs, CUserEntity& user);
};

#endif // !defined(MDMS_USERDAO_H__INCLUDED_)
