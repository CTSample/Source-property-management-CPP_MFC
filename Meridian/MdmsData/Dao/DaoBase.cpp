// DaoBase.cpp : implementation of CDaoBase.
//
#include "stdafx.h"
#include "Dao/DaoBase.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CString CDaoBase::AuditInsertValues(LPCTSTR pszUser) const
{
    CString str;
    CString strUser = CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszUser, 20));

    str.Format(_T("%s, %s, %s, %s"), (LPCTSTR)D().NowExpr(), (LPCTSTR)strUser, (LPCTSTR)D().NowExpr(), (LPCTSTR)strUser);
    return str;
}

CString CDaoBase::AuditUpdateSet(LPCTSTR pszUser) const
{
    CString str;

    str.Format(_T("UpdatedAt = %s, UpdatedBy = %s"), (LPCTSTR)D().NowExpr(),
               (LPCTSTR)CMdmsUtil::QuoteSql(CMdmsUtil::Truncate(pszUser, 20)));
    return str;
}
