// ReferenceDao.h : SYSTEM_PARAMETER, NUMBER_SEQUENCE and AUDIT_LOG access.
//
#if !defined(MDMS_REFERENCEDAO_H__INCLUDED_)
#define MDMS_REFERENCEDAO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Dao/DaoBase.h"

class MDMSDATA_API CParameterDao : public CDaoBase
{
public:
    CParameterDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    CString GetString(LPCTSTR pszKey, LPCTSTR pszDefault);
    long    GetInt(LPCTSTR pszKey, long lDefault);
    BOOL    GetBool(LPCTSTR pszKey, BOOL bDefault);
    double  GetDouble(LPCTSTR pszKey, double dDefault);
    BOOL    Exists(LPCTSTR pszKey);
    void    SetValue(LPCTSTR pszKey, LPCTSTR pszValue);          // throws if the key does not exist
    int     ListByCategory(LPCTSTR pszCategory, CStringArray& keysAndValues);   // "key=value"
};

class MDMSDATA_API CNumberingDao : public CDaoBase
{
public:
    CNumberingDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    // Returns the next formatted number (e.g. "SO001001") and advances the sequence.  The read-increment
    // runs in a transaction and re-checks the old value so two clients cannot receive the same number.
    CString Next(LPCTSTR pszSeqKey);
    long    PeekNextValue(LPCTSTR pszSeqKey);
    static CString Format(LPCTSTR pszPrefix, long lValue, int nPadding);
};

struct SAuditRecord
{
    CString strUser;
    CString strWorkstation;
    CString strEventType;     // LOGIN, LOGIN_FAIL, CREATE, UPDATE, DELETE, ALLOCATE, SHIP, ...
    CString strEntityType;
    CString strEntityKey;
    CString strDescription;
    CString strBefore;
    CString strAfter;
    CString strOutcome;       // SUCCESS | FAILURE | DENIED
    CString strCorrelationId;
};

class MDMSDATA_API CAuditDao : public CDaoBase
{
public:
    CAuditDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    void Write(const SAuditRecord& rec);
    int  CountForEntity(LPCTSTR pszEntityType, LPCTSTR pszEntityKey);
    int  CountByEvent(LPCTSTR pszEventType, const COleDateTime& from, const COleDateTime& to);
};

#endif // !defined(MDMS_REFERENCEDAO_H__INCLUDED_)
