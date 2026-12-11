// AuthService.h : login, lockout, password change/reset (spec section 4.3).
//
#if !defined(MDMS_AUTHSERVICE_H__INCLUDED_)
#define MDMS_AUTHSERVICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Connection/DbConnection.h"

class MDMSBUSINESS_API CAuthService
{
public:
    CAuthService(CDbConnection* pConn) : m_pConn(pConn) {}

    // Authenticates and starts the session.  Throws CSecurityException with a deliberately generic message for
    // unknown user / wrong password / inactive account; MDMS_E_ACCOUNT_LOCKED for a locked account.
    // Returns TRUE when the user must change the password before continuing.
    BOOL Login(LPCTSTR pszUserName, LPCTSTR pszPassword, LPCTSTR pszWorkstation);
    void Logout();

    void ChangePassword(LPCTSTR pszUserName, LPCTSTR pszOldPassword, LPCTSTR pszNewPassword);
    void ResetPassword(LPCTSTR pszUserName, LPCTSTR pszTempPassword);    // needs ADMIN_USER
    void Unlock(LPCTSTR pszUserName);                                    // needs ADMIN_USER

private:
    CDbConnection* m_pConn;
};

#endif // !defined(MDMS_AUTHSERVICE_H__INCLUDED_)
