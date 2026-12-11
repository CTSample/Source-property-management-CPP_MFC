// AuthService.cpp : implementation of CAuthService.
//
#include "stdafx.h"
#include "Services/AuthService.h"
#include "Services/AuditService.h"
#include "Security/MdmsSession.h"
#include "Security/PermissionChecker.h"
#include "MdmsData/Dao/UserDao.h"
#include "MdmsData/Dao/ReferenceDao.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/Crypto.h"
#include "MdmsCommon/Infrastructure/Logger.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BOOL CAuthService::Login(LPCTSTR pszUserName, LPCTSTR pszPassword, LPCTSTR pszWorkstation)
{
    CUserDao users(m_pConn);
    CParameterDao params(m_pConn);
    CAuditService audit(m_pConn);
    SUserCredentials cred;
    CUserEntity user;
    CStringArray perms;
    CString strHash;
    CString strWh;
    long lMaxFailures = params.GetInt(_T("Login.MaxFailures"), MDMS_DEFAULT_MAX_FAILURES);

    if (CMdmsUtil::IsBlank(pszUserName) || CMdmsUtil::IsBlank(pszPassword))
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("Invalid user name or password."));

    if (!users.GetCredentials(pszUserName, cred) || !cred.bActive)
    {
        users.AddLoginHistory(pszUserName, FALSE, pszWorkstation);
        audit.LogAs(pszUserName, _T("LOGIN_FAIL"), _T("Unknown or inactive user"), _T("FAILURE"));
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("Invalid user name or password."));
    }
    if (cred.bLocked)
    {
        users.AddLoginHistory(pszUserName, FALSE, pszWorkstation);
        audit.LogAs(pszUserName, _T("LOGIN_FAIL"), _T("Account is locked"), _T("DENIED"));
        throw new CSecurityException(MDMS_E_ACCOUNT_LOCKED, _T("This account is locked. Contact an administrator."));
    }

    strHash = CCrypto::HashPassword(cred.strSalt, pszPassword);
    if (!CCrypto::HashesEqual(strHash, cred.strHash))
    {
        int nFailures = users.RecordFailure(cred.lUserId);

        users.AddLoginHistory(pszUserName, FALSE, pszWorkstation);
        if (nFailures >= lMaxFailures)
        {
            users.SetLocked(cred.lUserId, TRUE);
            audit.LogAs(pszUserName, _T("ACCOUNT_LOCKED"), _T("Locked after repeated failed logins"), _T("DENIED"));
        }
        else
            audit.LogAs(pszUserName, _T("LOGIN_FAIL"), _T("Wrong password"), _T("FAILURE"));
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("Invalid user name or password."));
    }

    users.RecordSuccess(cred.lUserId);
    users.AddLoginHistory(pszUserName, TRUE, pszWorkstation);
    if (!users.FindById(cred.lUserId, user))
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("Invalid user name or password."));
    users.LoadRoles(cred.lUserId, user.roles);
    users.LoadPermissions(cred.lUserId, perms);
    if (user.lDefaultWarehouseId > 0)
    {
        CString strSql;
        strSql.Format(_T("SELECT Code FROM WAREHOUSE WHERE WarehouseId = %ld"), user.lDefaultWarehouseId);
        strWh = m_pConn->QueryString(strSql, _T(""));
    }
    CMdmsSession::Instance()->Begin(user, perms, strWh, pszWorkstation);
    CLogger::Instance()->SetContext(user.strUserName, strWh);
    audit.Log(_T("LOGIN"), _T("USER"), user.strUserName, _T("Login succeeded"), NULL, NULL, _T("SUCCESS"));
    CLogger::Instance()->Write(MDMS_LOG_INFO, _T("Auth"), _T("Login ok: ") + user.strUserName);
    return cred.bMustChange;
}

void CAuthService::Logout()
{
    CAuditService audit(m_pConn);

    if (CMdmsSession::Instance()->IsLoggedIn())
    {
        audit.Log(_T("LOGOUT"), _T("USER"), CMdmsSession::Instance()->GetUserName(), _T("Logout"), NULL, NULL, _T("SUCCESS"));
        CMdmsSession::Instance()->End();
        CLogger::Instance()->SetContext(_T(""), _T(""));
    }
}

void CAuthService::ChangePassword(LPCTSTR pszUserName, LPCTSTR pszOldPassword, LPCTSTR pszNewPassword)
{
    CUserDao users(m_pConn);
    CParameterDao params(m_pConn);
    CAuditService audit(m_pConn);
    SUserCredentials cred;
    CString strReason;
    CString strSalt;

    if (!users.GetCredentials(pszUserName, cred))
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("Invalid user name or password."));
    if (!CCrypto::HashesEqual(CCrypto::HashPassword(cred.strSalt, pszOldPassword), cred.strHash))
    {
        audit.LogAs(pszUserName, _T("PWD_CHANGE_FAIL"), _T("Old password incorrect"), _T("FAILURE"));
        throw new CSecurityException(MDMS_E_BAD_CREDENTIALS, _T("The current password is incorrect."));
    }
    if (!CCrypto::CheckPasswordPolicy(pszNewPassword, pszUserName, (int)params.GetInt(_T("Password.MinLength"), MDMS_MIN_PASSWORD_LEN), strReason))
        throw new CSecurityException(MDMS_E_PASSWORD_POLICY, strReason);
    if (CCrypto::HashesEqual(CCrypto::HashPassword(cred.strSalt, pszNewPassword), cred.strHash))
        throw new CSecurityException(MDMS_E_PASSWORD_POLICY, _T("The new password must differ from the current one."));
    strSalt = CCrypto::GenerateSalt();
    users.SetPassword(cred.lUserId, strSalt, CCrypto::HashPassword(strSalt, pszNewPassword), FALSE, pszUserName);
    audit.LogAs(pszUserName, _T("PWD_CHANGE"), _T("Password changed"), _T("SUCCESS"));
}

void CAuthService::ResetPassword(LPCTSTR pszUserName, LPCTSTR pszTempPassword)
{
    CUserDao users(m_pConn);
    CAuditService audit(m_pConn);
    SUserCredentials cred;
    CString strReason;
    CString strSalt;

    CPermissionChecker::Require(MDMS_PERM_ADMIN_USER);
    if (!users.GetCredentials(pszUserName, cred))
        throw new CBusinessRuleException(MDMS_E_NOT_FOUND, _T("User not found."), pszUserName);
    if (!CCrypto::CheckPasswordPolicy(pszTempPassword, pszUserName, MDMS_MIN_PASSWORD_LEN, strReason))
        throw new CSecurityException(MDMS_E_PASSWORD_POLICY, strReason);
    strSalt = CCrypto::GenerateSalt();
    users.SetPassword(cred.lUserId, strSalt, CCrypto::HashPassword(strSalt, pszTempPassword), TRUE,
                      CMdmsSession::Instance()->GetUserName());
    audit.Log(_T("PWD_RESET"), _T("USER"), pszUserName, _T("Password reset by administrator"), NULL, NULL, _T("SUCCESS"));
}

void CAuthService::Unlock(LPCTSTR pszUserName)
{
    CUserDao users(m_pConn);
    CAuditService audit(m_pConn);
    SUserCredentials cred;

    CPermissionChecker::Require(MDMS_PERM_ADMIN_USER);
    if (!users.GetCredentials(pszUserName, cred))
        throw new CBusinessRuleException(MDMS_E_NOT_FOUND, _T("User not found."), pszUserName);
    users.SetLocked(cred.lUserId, FALSE);
    audit.Log(_T("UNLOCK"), _T("USER"), pszUserName, _T("Account unlocked"), NULL, NULL, _T("SUCCESS"));
}
