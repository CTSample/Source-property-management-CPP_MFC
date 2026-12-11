// DaoBase.h : common base of all data-access objects.
//
// A DAO owns no connection; it borrows the CDbConnection of the calling thread.  DAOs build SQL text
// through CSqlDialect and never contain business rules (rules live in MdmsBusiness).
//
#if !defined(MDMS_DAOBASE_H__INCLUDED_)
#define MDMS_DAOBASE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Connection/DbConnection.h"
#include "MdmsData/Recordsets/DbResult.h"

class MDMSDATA_API CDaoBase
{
public:
    CDaoBase(CDbConnection* pConn) : m_pConn(pConn) {}
    virtual ~CDaoBase() {}

    CDbConnection*     Conn() const { return m_pConn; }
    const CSqlDialect& D() const    { return m_pConn->Dialect(); }

protected:
    // "CreatedAt, CreatedBy, UpdatedAt, UpdatedBy" values for an INSERT into an audited table.
    CString AuditInsertValues(LPCTSTR pszUser) const;
    // "UpdatedAt = <now>, UpdatedBy = '<user>'" fragment for an UPDATE of an audited table.
    CString AuditUpdateSet(LPCTSTR pszUser) const;

    CDbConnection* m_pConn;
};

#endif // !defined(MDMS_DAOBASE_H__INCLUDED_)
