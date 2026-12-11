// MdmsException.h : exception hierarchy thrown by the Data and Business tiers.
//
// Convention (docs/memory-ownership.md): exceptions are thrown with "throw new CXxxException(...)"
// and the catcher calls e->Delete().  Service methods never let a raw CDBException escape; the
// data tier converts it to CDataException.
//
#if !defined(MDMS_MDMSEXCEPTION_H__INCLUDED_)
#define MDMS_MDMSEXCEPTION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsCommon/MdmsErrors.h"

class MDMSCOMMON_API CMdmsException : public CException
{
    DECLARE_DYNAMIC(CMdmsException)
public:
    CMdmsException(int nCode, LPCTSTR pszMessage, LPCTSTR pszContext = NULL);
    virtual ~CMdmsException();

    virtual BOOL GetErrorMessage(LPTSTR lpszError, UINT nMaxError, PUINT pnHelpContext = NULL) MDMS_EXC_CONST;

    int            GetCode() const    { return m_nCode; }
    const CString& GetText() const    { return m_strMessage; }
    const CString& GetContext() const { return m_strContext; }

    // One line suitable for the log: "[3001] Access denied (ORD_ALLOCATE)".
    CString Describe() const;

    // Turns any MFC exception into readable text (used by UI handlers and workers).
    static CString DescribeAny(CException* pEx);

protected:
    int     m_nCode;
    CString m_strMessage;
    CString m_strContext;
};

// Field-level validation failure (MDMS_E_VALIDATION family).
class MDMSCOMMON_API CValidationException : public CMdmsException
{
    DECLARE_DYNAMIC(CValidationException)
public:
    CValidationException(LPCTSTR pszField, LPCTSTR pszMessage, int nCode = MDMS_E_VALIDATION);
    const CString& GetField() const { return m_strField; }
protected:
    CString m_strField;
};

// Business rule refused the operation (credit limit, stock, state machine ...).
class MDMSCOMMON_API CBusinessRuleException : public CMdmsException
{
    DECLARE_DYNAMIC(CBusinessRuleException)
public:
    CBusinessRuleException(int nCode, LPCTSTR pszMessage, LPCTSTR pszEntity = NULL);
};

// Authentication / authorisation failure.
class MDMSCOMMON_API CSecurityException : public CMdmsException
{
    DECLARE_DYNAMIC(CSecurityException)
public:
    CSecurityException(int nCode, LPCTSTR pszMessage, LPCTSTR pszPermission = NULL);
    const CString& GetPermission() const { return m_strContext; }
};

// Database failure; carries the statement text (never parameter values for credentials) and native code.
class MDMSCOMMON_API CDataException : public CMdmsException
{
    DECLARE_DYNAMIC(CDataException)
public:
    CDataException(int nCode, LPCTSTR pszMessage, LPCTSTR pszSql = NULL, long lNativeError = 0);
    long GetNativeError() const { return m_lNativeError; }
protected:
    long m_lNativeError;
};

#endif // !defined(MDMS_MDMSEXCEPTION_H__INCLUDED_)
