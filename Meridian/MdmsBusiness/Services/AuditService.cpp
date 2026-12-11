// AuditService.cpp : implementation of CAuditService.
//
#include "stdafx.h"
#include "Services/AuditService.h"
#include "Security/MdmsSession.h"
#include "MdmsData/Dao/ReferenceDao.h"
#include "MdmsCommon/Exceptions/MdmsException.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Infrastructure/Logger.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CAuditService::Log(LPCTSTR pszEvent, LPCTSTR pszEntityType, LPCTSTR pszEntityKey, LPCTSTR pszDescription,
                        LPCTSTR pszBefore, LPCTSTR pszAfter, LPCTSTR pszOutcome)
{
    SAuditRecord rec;
    CAuditDao dao(m_pConn);

    rec.strUser = CMdmsSession::Instance()->GetUserName();
    rec.strWorkstation = CMdmsSession::Instance()->GetWorkstation();
    rec.strEventType = pszEvent;
    rec.strEntityType = pszEntityType;
    rec.strEntityKey = pszEntityKey;
    rec.strDescription = pszDescription;
    rec.strBefore = pszBefore;
    rec.strAfter = pszAfter;
    rec.strOutcome = pszOutcome;
    try
    {
        dao.Write(rec);
    }
    catch (CException* e)
    {
        CLogger::Instance()->Write(MDMS_LOG_ERROR, _T("Audit"), _T("Audit write failed: ") + CMdmsException::DescribeAny(e));
        e->Delete();
    }
}

void CAuditService::LogAs(LPCTSTR pszUser, LPCTSTR pszEvent, LPCTSTR pszDescription, LPCTSTR pszOutcome)
{
    SAuditRecord rec;
    CAuditDao dao(m_pConn);

    rec.strUser = pszUser;
    rec.strWorkstation = CMdmsUtil::GetWorkstationName();
    rec.strEventType = pszEvent;
    rec.strEntityType = _T("USER");
    rec.strEntityKey = pszUser;
    rec.strDescription = pszDescription;
    rec.strOutcome = pszOutcome;
    try
    {
        dao.Write(rec);
    }
    catch (CException* e)
    {
        CLogger::Instance()->Write(MDMS_LOG_ERROR, _T("Audit"), _T("Audit write failed: ") + CMdmsException::DescribeAny(e));
        e->Delete();
    }
}
