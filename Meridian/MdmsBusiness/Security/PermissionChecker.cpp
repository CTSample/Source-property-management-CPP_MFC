// PermissionChecker.cpp : implementation of CPermissionChecker.
//
#include "stdafx.h"
#include "Security/PermissionChecker.h"
#include "Security/MdmsSession.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Infrastructure/Logger.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BOOL CPermissionChecker::Has(LPCTSTR pszPermission)
{
    return CMdmsSession::Instance()->HasPermission(pszPermission);
}

void CPermissionChecker::Require(LPCTSTR pszPermission)
{
    CString strMsg;

    if (CMdmsSession::Instance()->HasPermission(pszPermission))
        return;
    strMsg.Format(_T("Access denied: %s requires permission %s"), (LPCTSTR)CMdmsSession::Instance()->GetUserName(), pszPermission);
    CLogger::Instance()->Write(MDMS_LOG_WARN, _T("Security"), strMsg);
    throw new CSecurityException(MDMS_E_ACCESS_DENIED, _T("You do not have permission to perform this action."), pszPermission);
}

void CPermissionChecker::RequireAny(LPCTSTR pszPermissionList)
{
    CStringArray list;
    int i;

    CMdmsUtil::Split(pszPermissionList, ',', list);
    for (i = 0; i < list.GetSize(); i++)
    {
        if (CMdmsSession::Instance()->HasPermission(CMdmsUtil::Trim(list.GetAt(i))))
            return;
    }
    throw new CSecurityException(MDMS_E_ACCESS_DENIED, _T("You do not have permission to perform this action."), pszPermissionList);
}
