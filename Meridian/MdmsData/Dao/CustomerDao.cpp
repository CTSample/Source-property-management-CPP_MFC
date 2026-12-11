// CustomerDao.cpp : implementation of CCustomerDao.
//
#include "stdafx.h"
#include "Dao/CustomerDao.h"
#include "MdmsCommon/Infrastructure/MdmsUtil.h"
#include "MdmsCommon/Exceptions/MdmsException.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const TCHAR* const CCustomerDao::SELECT_CUSTOMER =
    _T("SELECT CustomerId, CustomerCode, Name, TradeName, GroupId, Status, TaxExempt, TaxCertNo, BillAddr1, BillAddr2, ")
    _T("BillCity, BillRegion, BillPostal, BillCountry, Phone, Fax, Email, Salesperson, PriceListId, TermsId, CreditLimit, ")
    _T("HoldReason, Notes FROM CUSTOMER ");

void CCustomerDao::FillCustomer(CDbResult& rs, CCustomerEntity& c)
{
    c.Reset();
    c.lCustomerId = rs.GetLong(0);
    c.strCode = rs.GetString(1);
    c.strName = rs.GetString(2);
    c.strTradeName = rs.GetString(3);
    c.lGroupId = rs.GetLong(4);
    c.strStatus = rs.GetString(5);
    c.bTaxExempt = rs.GetBool(6);
    c.strTaxCertNo = rs.GetString(7);
    c.strBillAddr1 = rs.GetString(8);
    c.strBillAddr2 = rs.GetString(9);
    c.strBillCity = rs.GetString(10);
    c.strBillRegion = rs.GetString(11);
    c.strBillPostal = rs.GetString(12);
    c.strBillCountry = rs.GetString(13);
    c.strPhone = rs.GetString(14);
    c.strFax = rs.GetString(15);
    c.strEmail = rs.GetString(16);
    c.strSalesperson = rs.GetString(17);
    c.lPriceListId = rs.GetLong(18);
    c.lTermsId = rs.GetLong(19);
    c.curCreditLimit = rs.GetCurrency(20);
    c.strHoldReason = rs.GetString(21);
    c.strNotes = rs.GetString(22);
}

BOOL CCustomerDao::FindById(long lCustomerId, CCustomerEntity& cust)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE CustomerId = %ld"), SELECT_CUSTOMER, lCustomerId);
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillCustomer(rs, cust);
    return TRUE;
}

BOOL CCustomerDao::FindByCode(LPCTSTR pszCode, CCustomerEntity& cust)
{
    CDbResult rs(m_pConn);
    CString strSql;

    strSql.Format(_T("%sWHERE CustomerCode = %s"), SELECT_CUSTOMER, (LPCTSTR)CMdmsUtil::QuoteSql(pszCode));
    rs.Open(strSql);
    if (rs.IsEof())
        return FALSE;
    FillCustomer(rs, cust);
    return TRUE;
}

BOOL CCustomerDao::CodeExists(LPCTSTR pszCode, long lExceptId)
{
    CString strSql;

    strSql.Format(_T("SELECT CustomerId FROM CUSTOMER WHERE CustomerCode = %s AND CustomerId <> %ld"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(pszCode), lExceptId);
    return m_pConn->Exists(strSql);
}

long CCustomerDao::Insert(const CCustomerEntity& c, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("INSERT INTO CUSTOMER (CustomerCode, Name, TradeName, GroupId, Status, TaxExempt, TaxCertNo, BillAddr1, ")
                  _T("BillAddr2, BillCity, BillRegion, BillPostal, BillCountry, Phone, Fax, Email, Salesperson, PriceListId, ")
                  _T("TermsId, CreditLimit, HoldReason, Notes, CreatedAt, CreatedBy, UpdatedAt, UpdatedBy) VALUES ")
                  _T("(%s, %s, %s, %ld, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %ld, %ld, %s, %s, %s, %s)"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strCode), (LPCTSTR)CMdmsUtil::QuoteSql(c.strName),
                  (LPCTSTR)D().NullOrString(c.strTradeName), c.lGroupId, (LPCTSTR)CMdmsUtil::QuoteSql(c.strStatus),
                  (LPCTSTR)D().BoolLiteral(c.bTaxExempt), (LPCTSTR)D().NullOrString(c.strTaxCertNo),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillAddr1), (LPCTSTR)D().NullOrString(c.strBillAddr2),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillCity), (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillRegion),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillPostal), (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillCountry),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strPhone), (LPCTSTR)D().NullOrString(c.strFax),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strEmail), (LPCTSTR)CMdmsUtil::QuoteSql(c.strSalesperson),
                  c.lPriceListId, c.lTermsId, (LPCTSTR)D().MoneyLiteral(c.curCreditLimit),
                  (LPCTSTR)D().NullOrString(c.strHoldReason), (LPCTSTR)D().NullOrString(c.strNotes),
                  (LPCTSTR)AuditInsertValues(pszActor));
    return m_pConn->InsertGetId(strSql);
}

void CCustomerDao::Update(const CCustomerEntity& c, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("UPDATE CUSTOMER SET Name = %s, TradeName = %s, GroupId = %ld, TaxExempt = %s, TaxCertNo = %s, ")
                  _T("BillAddr1 = %s, BillAddr2 = %s, BillCity = %s, BillRegion = %s, BillPostal = %s, BillCountry = %s, ")
                  _T("Phone = %s, Fax = %s, Email = %s, Salesperson = %s, PriceListId = %ld, TermsId = %ld, ")
                  _T("CreditLimit = %s, Notes = %s, %s WHERE CustomerId = %ld"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strName), (LPCTSTR)D().NullOrString(c.strTradeName), c.lGroupId,
                  (LPCTSTR)D().BoolLiteral(c.bTaxExempt), (LPCTSTR)D().NullOrString(c.strTaxCertNo),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillAddr1), (LPCTSTR)D().NullOrString(c.strBillAddr2),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillCity), (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillRegion),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillPostal), (LPCTSTR)CMdmsUtil::QuoteSql(c.strBillCountry),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strPhone), (LPCTSTR)D().NullOrString(c.strFax),
                  (LPCTSTR)CMdmsUtil::QuoteSql(c.strEmail), (LPCTSTR)CMdmsUtil::QuoteSql(c.strSalesperson),
                  c.lPriceListId, c.lTermsId, (LPCTSTR)D().MoneyLiteral(c.curCreditLimit),
                  (LPCTSTR)D().NullOrString(c.strNotes), (LPCTSTR)AuditUpdateSet(pszActor), c.lCustomerId);
    m_pConn->Execute(strSql);
}

void CCustomerDao::SetStatus(long lCustomerId, LPCTSTR pszStatus, LPCTSTR pszReason, LPCTSTR pszActor)
{
    CString strSql;

    strSql.Format(_T("UPDATE CUSTOMER SET Status = %s, HoldReason = %s, %s WHERE CustomerId = %ld"),
                  (LPCTSTR)CMdmsUtil::QuoteSql(pszStatus), (LPCTSTR)D().NullOrString(pszReason),
                  (LPCTSTR)AuditUpdateSet(pszActor), lCustomerId);
    m_pConn->Execute(strSql);
}

int CCustomerDao::Search(LPCTSTR pszPrefix, int nMaxRows, CTypedPtrArray<CPtrArray, CCustomerEntity*>& results)
{
    CDbResult rs(m_pConn);
    CString strSql;
    CString strWhere;

    if (!CMdmsUtil::IsBlank(pszPrefix))
        strWhere.Format(_T("WHERE Name LIKE %s OR CustomerCode LIKE %s "), (LPCTSTR)D().LikePrefix(pszPrefix),
                        (LPCTSTR)D().LikePrefix(pszPrefix));
    strSql.Format(_T("SELECT %sCustomerId, CustomerCode, Name, TradeName, GroupId, Status, TaxExempt, TaxCertNo, BillAddr1, ")
                  _T("BillAddr2, BillCity, BillRegion, BillPostal, BillCountry, Phone, Fax, Email, Salesperson, PriceListId, ")
                  _T("TermsId, CreditLimit, HoldReason, Notes FROM CUSTOMER %sORDER BY Name"),
                  (LPCTSTR)D().TopClause(nMaxRows), (LPCTSTR)strWhere);
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        CCustomerEntity* pCust = new CCustomerEntity;
        FillCustomer(rs, *pCust);
        results.Add(pCust);
        rs.MoveNext();
    }
    return results.GetSize();
}

int CCustomerDao::CountAll()
{
    return (int)m_pConn->QueryLong(_T("SELECT COUNT(*) FROM CUSTOMER"), 0);
}

COleCurrency CCustomerDao::GetOpenInvoiceBalance(long lCustomerId)
{
    CString strSql;

    strSql.Format(_T("SELECT SUM(Total - AmountPaid) FROM INVOICE WHERE CustomerId = %ld AND Status <> 'PAID'"), lCustomerId);
    return CMdmsUtil::MoneyFromDouble(m_pConn->QueryDouble(strSql, 0.0));
}

COleCurrency CCustomerDao::GetOpenOrderValue(long lCustomerId, long lExceptOrderId)
{
    CString strSql;

    strSql.Format(_T("SELECT SUM(Total) FROM SALES_ORDER WHERE CustomerId = %ld AND OrderId <> %ld AND Status IN ")
                  _T("('OPEN', 'CONFIRMED', 'ALLOCATED', 'PICKED', 'SHIPPED')"), lCustomerId, lExceptOrderId);
    return CMdmsUtil::MoneyFromDouble(m_pConn->QueryDouble(strSql, 0.0));
}

long CCustomerDao::GetOverdueDays(long lCustomerId, const COleDateTime& asOf)
{
    CDbResult rs(m_pConn);
    CString strSql;
    long lMax = 0;

    strSql.Format(_T("SELECT DueDate FROM INVOICE WHERE CustomerId = %ld AND Status <> 'PAID' AND DocType = 'INVOICE' AND DueDate < %s"),
                  lCustomerId, (LPCTSTR)D().DateOnlyLiteral(asOf));
    rs.Open(strSql);
    while (!rs.IsEof())
    {
        COleDateTime due = rs.GetDate(0);
        if (due.GetStatus() == COleDateTime::valid)
        {
            long lDays = CMdmsUtil::DaysBetween(due, asOf);
            if (lDays > lMax)
                lMax = lDays;
        }
        rs.MoveNext();
    }
    return lMax;
}
