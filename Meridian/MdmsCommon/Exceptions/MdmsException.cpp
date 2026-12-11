// MdmsException.cpp : implementation of the Meridian exception hierarchy.
//
#include "stdafx.h"
#include "Exceptions/MdmsException.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CMdmsException, CException)
IMPLEMENT_DYNAMIC(CValidationException, CMdmsException)
IMPLEMENT_DYNAMIC(CBusinessRuleException, CMdmsException)
IMPLEMENT_DYNAMIC(CSecurityException, CMdmsException)
IMPLEMENT_DYNAMIC(CDataException, CMdmsException)

/////////////////////////////////////////////////////////////////////////////
// CMdmsException

CMdmsException::CMdmsException(int nCode, LPCTSTR pszMessage, LPCTSTR pszContext)
{
    m_nCode = nCode;
    m_strMessage = (pszMessage != NULL) ? pszMessage : _T("");
    m_strContext = (pszContext != NULL) ? pszContext : _T("");
}

CMdmsException::~CMdmsException()
{
}

BOOL CMdmsException::GetErrorMessage(LPTSTR lpszError, UINT nMaxError, PUINT pnHelpContext) MDMS_EXC_CONST
{
    if (pnHelpContext != NULL)
        *pnHelpContext = 0;
    if (lpszError == NULL || nMaxError == 0)
        return FALSE;
    lstrcpyn(lpszError, m_strMessage, nMaxError);
    return TRUE;
}

CString CMdmsException::Describe() const
{
    CString str;
    if (m_strContext.IsEmpty())
        str.Format(_T("[%d] %s"), m_nCode, (LPCTSTR)m_strMessage);
    else
        str.Format(_T("[%d] %s (%s)"), m_nCode, (LPCTSTR)m_strMessage, (LPCTSTR)m_strContext);
    return str;
}

CString CMdmsException::DescribeAny(CException* pEx)
{
    CString str;
    TCHAR szBuf[512];

    if (pEx == NULL)
        return _T("Unknown error");
    if (pEx->IsKindOf(RUNTIME_CLASS(CMdmsException)))
        return ((CMdmsException*)pEx)->Describe();
    szBuf[0] = '\0';
    if (pEx->GetErrorMessage(szBuf, sizeof(szBuf)) && szBuf[0] != '\0')
        str = szBuf;
    else
        str = _T("Unexpected error");
    return str;
}

/////////////////////////////////////////////////////////////////////////////
// Derived classes

CValidationException::CValidationException(LPCTSTR pszField, LPCTSTR pszMessage, int nCode)
    : CMdmsException(nCode, pszMessage, pszField)
{
    m_strField = (pszField != NULL) ? pszField : _T("");
}

CBusinessRuleException::CBusinessRuleException(int nCode, LPCTSTR pszMessage, LPCTSTR pszEntity)
    : CMdmsException(nCode, pszMessage, pszEntity)
{
}

CSecurityException::CSecurityException(int nCode, LPCTSTR pszMessage, LPCTSTR pszPermission)
    : CMdmsException(nCode, pszMessage, pszPermission)
{
}

CDataException::CDataException(int nCode, LPCTSTR pszMessage, LPCTSTR pszSql, long lNativeError)
    : CMdmsException(nCode, pszMessage, pszSql)
{
    m_lNativeError = lNativeError;
}
