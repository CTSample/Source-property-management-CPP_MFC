// CustomerDao.h : CUSTOMER access plus the receivable figures used by the credit check.
//
#if !defined(MDMS_CUSTOMERDAO_H__INCLUDED_)
#define MDMS_CUSTOMERDAO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsData/Dao/DaoBase.h"
#include "MdmsCommon/Domain/Entities.h"

class MDMSDATA_API CCustomerDao : public CDaoBase
{
public:
    CCustomerDao(CDbConnection* pConn) : CDaoBase(pConn) {}

    BOOL FindById(long lCustomerId, CCustomerEntity& cust);
    BOOL FindByCode(LPCTSTR pszCode, CCustomerEntity& cust);
    long Insert(const CCustomerEntity& cust, LPCTSTR pszActor);
    void Update(const CCustomerEntity& cust, LPCTSTR pszActor);
    void SetStatus(long lCustomerId, LPCTSTR pszStatus, LPCTSTR pszReason, LPCTSTR pszActor);
    BOOL CodeExists(LPCTSTR pszCode, long lExceptId);

    // Name or code prefix search, ordered by name; caller deletes the elements.
    int  Search(LPCTSTR pszPrefix, int nMaxRows, CTypedPtrArray<CPtrArray, CCustomerEntity*>& results);
    int  CountAll();

    // Receivable exposure (spec section 5.3): open invoices minus credits, plus open order value not yet invoiced.
    COleCurrency GetOpenInvoiceBalance(long lCustomerId);
    COleCurrency GetOpenOrderValue(long lCustomerId, long lExceptOrderId);
    long         GetOverdueDays(long lCustomerId, const COleDateTime& asOf);   // max days past due, 0 if none

private:
    void FillCustomer(CDbResult& rs, CCustomerEntity& cust);
    static const TCHAR* const SELECT_CUSTOMER;
};

#endif // !defined(MDMS_CUSTOMERDAO_H__INCLUDED_)
