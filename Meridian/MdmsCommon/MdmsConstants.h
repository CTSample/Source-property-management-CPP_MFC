// MdmsConstants.h : permission codes, status values, limits and event ids shared by all modules.
//
#if !defined(MDMS_CONSTANTS_H__INCLUDED_)
#define MDMS_CONSTANTS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// ---------------------------------------------------------------------------
// Permission codes (spec section 4.3).  Stored in ROLE_PERMISSION.PermissionCode.
// ---------------------------------------------------------------------------
#define MDMS_PERM_CUST_VIEW      _T("CUST_VIEW")
#define MDMS_PERM_CUST_EDIT      _T("CUST_EDIT")
#define MDMS_PERM_CUST_CREDIT    _T("CUST_CREDIT")
#define MDMS_PERM_SUPP_VIEW      _T("SUPP_VIEW")
#define MDMS_PERM_SUPP_EDIT      _T("SUPP_EDIT")
#define MDMS_PERM_PROD_VIEW      _T("PROD_VIEW")
#define MDMS_PERM_PROD_EDIT      _T("PROD_EDIT")
#define MDMS_PERM_PRICE_EDIT     _T("PRICE_EDIT")
#define MDMS_PERM_STOCK_VIEW     _T("STOCK_VIEW")
#define MDMS_PERM_STOCK_ADJUST   _T("STOCK_ADJUST")
#define MDMS_PERM_STOCK_TRANSFER _T("STOCK_TRANSFER")
#define MDMS_PERM_ORD_VIEW       _T("ORD_VIEW")
#define MDMS_PERM_ORD_EDIT       _T("ORD_EDIT")
#define MDMS_PERM_ORD_ALLOCATE   _T("ORD_ALLOCATE")
#define MDMS_PERM_ORD_SHIP       _T("ORD_SHIP")
#define MDMS_PERM_ORD_RETURN     _T("ORD_RETURN")
#define MDMS_PERM_PO_VIEW        _T("PO_VIEW")
#define MDMS_PERM_PO_EDIT        _T("PO_EDIT")
#define MDMS_PERM_PO_APPROVE     _T("PO_APPROVE")
#define MDMS_PERM_PO_RECEIVE     _T("PO_RECEIVE")
#define MDMS_PERM_INV_VIEW       _T("INV_VIEW")
#define MDMS_PERM_INV_POST       _T("INV_POST")
#define MDMS_PERM_PAY_ENTER      _T("PAY_ENTER")
#define MDMS_PERM_PAY_REVERSE    _T("PAY_REVERSE")
#define MDMS_PERM_RPT_VIEW       _T("RPT_VIEW")
#define MDMS_PERM_RPT_EXPORT     _T("RPT_EXPORT")
#define MDMS_PERM_ADMIN_REF      _T("ADMIN_REF")
#define MDMS_PERM_ADMIN_USER     _T("ADMIN_USER")
#define MDMS_PERM_AUDIT_VIEW     _T("AUDIT_VIEW")
#define MDMS_PERM_EDI_REVIEW     _T("EDI_REVIEW")
#define MDMS_PERM_JOB_ADMIN      _T("JOB_ADMIN")

#define MDMS_ROLE_SYSTEM_ADMIN   _T("SYSTEM_ADMIN")

// ---------------------------------------------------------------------------
// Database profiles (config\MeridianDMS.ini [Database] Profile=)
// ---------------------------------------------------------------------------
#define MDMS_DB_JET              _T("JET")
#define MDMS_DB_SQLSERVER        _T("SQLSERVER")

// ---------------------------------------------------------------------------
// Customer / order status values (must match the CHECK constraints in the schema)
// ---------------------------------------------------------------------------
#define MDMS_CUST_ACTIVE         _T("ACTIVE")
#define MDMS_CUST_ON_HOLD        _T("ON_HOLD")
#define MDMS_CUST_INACTIVE       _T("INACTIVE")

enum EOrderStatus
{
    MDMS_ORDST_QUOTE = 0,
    MDMS_ORDST_OPEN,
    MDMS_ORDST_CONFIRMED,
    MDMS_ORDST_ALLOCATED,
    MDMS_ORDST_PICKED,
    MDMS_ORDST_SHIPPED,
    MDMS_ORDST_INVOICED,
    MDMS_ORDST_CLOSED,
    MDMS_ORDST_CANCELLED,
    MDMS_ORDST_ON_CREDIT_HOLD,
    MDMS_ORDST_COUNT,
    MDMS_ORDST_UNKNOWN = -1
};

enum EAllocationPolicy
{
    MDMS_ALLOC_FULL_ONLY = 0,
    MDMS_ALLOC_PARTIAL,
    MDMS_ALLOC_NONE
};

// ---------------------------------------------------------------------------
// Limits and defaults
// ---------------------------------------------------------------------------
#define MDMS_MIN_PASSWORD_LEN        6
#define MDMS_MAX_PASSWORD_LEN        32
#define MDMS_SALT_LEN                16
#define MDMS_MD5_HEX_LEN             32
#define MDMS_DEFAULT_MAX_FAILURES    5
#define MDMS_DEFAULT_IDLE_MINUTES    30
#define MDMS_DEFAULT_WARN_SECONDS    60
#define MDMS_MAX_ORDER_LINES         200
#define MDMS_DEFAULT_LOG_RETENTION   30
#define MDMS_MAX_CSV_LINE            8192

// ---------------------------------------------------------------------------
// Event ids published through CEventHub (wParam of WM_MDMS_EVENT)
// ---------------------------------------------------------------------------
#define MDMS_EV_CUSTOMER_CHANGED     1001
#define MDMS_EV_PRODUCT_CHANGED      1002
#define MDMS_EV_SUPPLIER_CHANGED     1003
#define MDMS_EV_STOCK_CHANGED        1004
#define MDMS_EV_ORDER_CHANGED        1005
#define MDMS_EV_PO_CHANGED           1006
#define MDMS_EV_INVOICE_CHANGED      1007
#define MDMS_EV_PAYMENT_CHANGED      1008
#define MDMS_EV_EDI_ARRIVED          1009
#define MDMS_EV_JOB_FINISHED         1010
#define MDMS_EV_SESSION_CHANGED      1011
#define MDMS_EV_REFERENCE_CHANGED    1012

#endif // !defined(MDMS_CONSTANTS_H__INCLUDED_)
