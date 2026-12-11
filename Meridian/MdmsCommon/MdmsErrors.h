// MdmsErrors.h : numeric error codes carried by CMdmsException and written to the audit log.
//
#if !defined(MDMS_ERRORS_H__INCLUDED_)
#define MDMS_ERRORS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum EMdmsError
{
    MDMS_OK                    = 0,

    // 1xxx : validation
    MDMS_E_VALIDATION          = 1000,
    MDMS_E_REQUIRED_FIELD      = 1001,
    MDMS_E_FIELD_TOO_LONG      = 1002,
    MDMS_E_BAD_FORMAT          = 1003,
    MDMS_E_OUT_OF_RANGE        = 1004,
    MDMS_E_DUPLICATE_KEY       = 1005,

    // 2xxx : business rules
    MDMS_E_BUSINESS_RULE       = 2000,
    MDMS_E_CREDIT_LIMIT        = 2001,
    MDMS_E_INSUFFICIENT_STOCK  = 2002,
    MDMS_E_BAD_STATE           = 2003,
    MDMS_E_PERIOD_CLOSED       = 2004,
    MDMS_E_CUSTOMER_ON_HOLD    = 2005,
    MDMS_E_LAST_ADMIN          = 2006,

    // 3xxx : security
    MDMS_E_SECURITY            = 3000,
    MDMS_E_ACCESS_DENIED       = 3001,
    MDMS_E_BAD_CREDENTIALS     = 3002,
    MDMS_E_ACCOUNT_LOCKED      = 3003,
    MDMS_E_PASSWORD_POLICY     = 3004,

    // 4xxx : data access
    MDMS_E_DATA                = 4000,
    MDMS_E_CONNECT_FAILED      = 4001,
    MDMS_E_QUERY_FAILED        = 4002,
    MDMS_E_NOT_FOUND           = 4003,
    MDMS_E_CONCURRENCY         = 4004,
    MDMS_E_TRANSACTION         = 4005,

    // 5xxx : configuration / environment
    MDMS_E_CONFIG              = 5000,
    MDMS_E_FILE_IO             = 5001,
    MDMS_E_CRYPTO              = 5002,

    MDMS_E_UNEXPECTED          = 9999
};

#endif // !defined(MDMS_ERRORS_H__INCLUDED_)
