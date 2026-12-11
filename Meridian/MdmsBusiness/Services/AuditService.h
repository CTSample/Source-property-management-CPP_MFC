// AuditService.h : writes AUDIT_LOG rows on behalf of the current session.
//
#if !defined(MDMS_AUDITSERVICE_H__INCLUDED_)
#define MDMS_AUDITSERVICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Connection/DbConnection.h"

class MDMSBUSINESS_API CAuditService
{
public:
    CAuditService(CDbConnection* pConn) : m_pConn(pConn) {}

    // Audit failures are logged and swallowed: a failed audit write must not roll back business work.
    void Log(LPCTSTR pszEvent, LPCTSTR pszEntityType, LPCTSTR pszEntityKey, LPCTSTR pszDescription,
             LPCTSTR pszBefore, LPCTSTR pszAfter, LPCTSTR pszOutcome);
    void LogAs(LPCTSTR pszUser, LPCTSTR pszEvent, LPCTSTR pszDescription, LPCTSTR pszOutcome);

private:
    CDbConnection* m_pConn;
};

#endif // !defined(MDMS_AUDITSERVICE_H__INCLUDED_)
