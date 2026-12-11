// Validators.h : field-level and cross-field validation of the core entities.
//
// Validators are pure (no database access) so they are unit-testable.  Uniqueness checks (duplicate code or
// SKU) are done by the services, which call a DAO.  Every failure throws CValidationException naming the field.
//
#if !defined(MDMS_VALIDATORS_H__INCLUDED_)
#define MDMS_VALIDATORS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MdmsCommon/Domain/Entities.h"

class MDMSBUSINESS_API CCustomerValidator
{
public:
    static void Validate(const CCustomerEntity& cust);                  // throws CValidationException
    static BOOL IsValid(const CCustomerEntity& cust, CString& strFirstError);
};

class MDMSBUSINESS_API CProductValidator
{
public:
    static void Validate(const CProductEntity& prod);
    static BOOL IsValid(const CProductEntity& prod, CString& strFirstError);
};

class MDMSBUSINESS_API COrderValidator
{
public:
    // Header and line checks before an order is saved or confirmed.
    static void Validate(const COrderEntity& order);
    static BOOL IsValid(const COrderEntity& order, CString& strFirstError);
};

#endif // !defined(MDMS_VALIDATORS_H__INCLUDED_)
