# Architecture

Synthetic wholesale-distribution sample (orders, stock, purchasing, invoicing), written in the style of a 2001
Visual C++ 6.0 / MFC 4.2 desktop application. Based on the source under `Mdms*/`, `database/` and `config/`.
Status of each part is given in the last column of the project table; read `docs/build-progress.md` for the
detailed state.

```
 Desktop client (MFC, MDI)            Business tier (DLL)                 Data tier (DLL)               Data store
+------------------------+  calls  +--------------------------------+  +-------------------------+  +-----------------------+
| MdmsClient.exe         |-------->| MdmsBusiness.dll               |->| MdmsData.dll            |->| Jet 4.0  meridian.mdb |
|  CWinApp, CMDIFrameWnd |         |  CClientFacade (UI entry point)|  |  CDbConnection (ODBC)   |  |  (default demo)       |
|  login dialog, views   |         |  CAuthService, CAuditService   |  |  CDbTransaction         |  +-----------------------+
|  (in progress)         |         |  CPermissionChecker, session   |  |  CDbResult (row cache)  |  | SQL Server 2000       |
+------------------------+         |  validators, CCreditPolicy,    |  |  CSqlDialect (Jet/T-SQL)|  |  (schema + seed ready,|
                                   |  CPricingRules                 |  |  DAOs: user, customer,  |  |   never run)          |
 MdmsAdmin.exe, MdmsPriceBook.exe, +--------------------------------+  |  product/stock, params, |  +-----------------------+
 MdmsSched.exe (NT service):                  |                         |  numbering, audit       |
 scaffolds only                               v                         +-------------------------+
                                   +--------------------------------+
                                   | MdmsCommon.dll                 |   shared by every tier
                                   |  constants, messages, errors,  |
                                   |  exceptions, entities, utils,  |
                                   |  CryptoAPI MD5, logger, INI,   |
                                   |  CSV, event hub                |
                                   +--------------------------------+
```

Layering rule (enforced by `tools/verify_project.py`, check 5): Common <- Data <- Business <- UI. The UI never
includes `afxdb.h` or uses `CDatabase`/`CRecordset`; the business tier never uses dialogs or `AfxMessageBox`;
business rules never live in a message handler.

## Projects

| Project | Output | Kind | Role | Status |
|---|---|---|---|---|
| `MdmsCommon` | `MdmsCommon.dll` | MFC extension DLL | Constants, `WM_MDMS_*` messages, error codes, exception hierarchy, entities, string/money/date helpers, MD5, logger, INI config, CSV, event hub | Built and unit-tested (user's PC) |
| `MdmsData` | `MdmsData.dll` | MFC extension DLL | ODBC connection, transactions, SQL dialect, DAOs | Built; **no test has run it against a database yet** |
| `MdmsBusiness` | `MdmsBusiness.dll` | MFC extension DLL | Login/lockout, permissions, audit, validators, credit and pricing rules, `CClientFacade` for the UI | Rules built and tested; facade written, not yet built |
| `MdmsClient` | `MeridianDMS.exe` | MFC MDI application | Sign-in, dashboard, data grids | In progress (resources only so far) |
| `MdmsPriceBook` | `MdmsPriceBook.exe` | MFC application | Stand-alone price-book editor | Scaffold only |
| `MdmsAdmin` | `MdmsAdmin.exe` | MFC application | Database/admin utility | Scaffold only |
| `MdmsService` | `MdmsSched.exe` | NT service | Scheduled jobs (EDI import, reorder scan, purge) | Scaffold only |
| `MdmsTests` | `MdmsTests.exe` | Console | Self-registering unit-test runner (63 tests) | Built and run (user's PC) |

## Key flows

* **Sign-in**: `CClientFacade::Login` -> `CAuthService::Login` -> `CUserDao::GetCredentials` (salt + hash) ->
  `CCrypto::HashPassword` (`MD5(salt + password)`, lowercase hex) -> constant-length compare. A wrong password
  increments `FailedLogins`; at `Login.MaxFailures` (5) the account is locked. Success loads roles and
  permissions into `CMdmsSession` and writes `LOGIN_HISTORY` and `AUDIT_LOG` rows. Error text is deliberately
  generic ("Invalid user name or password.").
* **Authorisation**: enforced in the business tier with `CPermissionChecker::Require("CUST_VIEW")`, which throws
  `CSecurityException`. The UI will mirror it by enabling/disabling commands; the UI check is cosmetic only.
* **Data access**: DAOs build SQL text through `CSqlDialect` (date literals `#...#` vs `'...'`, booleans
  `True/False` vs `1/0`, `Now()` vs `GETDATE()`), run it on the calling thread's `CDbConnection`, and read rows
  through `CDbResult`, which fetches each column once, as text, in order, and caches the row (the Jet ODBC driver
  does not allow reading a column twice).
* **Errors**: exceptions are thrown with `throw new CxxException(...)` and caught by pointer with `e->Delete()`
  (MFC convention). The facade turns every exception into a message string; nothing escapes to the UI.
* **Transactions**: `CDbTransaction` is a scope guard; nested scopes only count depth, the outermost owns the
  real transaction, and a scope that is not committed rolls back. When the driver cannot transact (`CanTransact`
  is false) depth is still tracked and no ODBC transaction is started.

## Persistence

Connection-per-thread through MFC `CDatabase` (ODBC); no pool. 54 tables in ten groups, generated from
`tools/schema_def.py` into both dialects (`database/jet/*.sql`, `database/sqlserver/*.sql`):

| Group | Tables |
|---|---|
| Reference (10) | `SCHEMA_VERSION`, `WAREHOUSE`, `BIN_LOCATION`, `UNIT_OF_MEASURE`, `TAX_CODE`, `PAYMENT_TERMS`, `REASON_CODE`, `FISCAL_PERIOD`, `NUMBER_SEQUENCE`, `SYSTEM_PARAMETER` |
| Customers (4) | `CUSTOMER_GROUP`, `CUSTOMER`, `CUSTOMER_SHIPTO`, `CUSTOMER_CONTACT` |
| Catalogue and pricing (6) | `PRICE_LIST`, `PRODUCT_CATEGORY`, `PRODUCT`, `PRODUCT_UOM`, `PRICE_LIST_ITEM`, `DISCOUNT_RULE` |
| Suppliers (2) | `SUPPLIER`, `SUPPLIER_PRODUCT` |
| Inventory (4) | `STOCK_LEVEL`, `STOCK_MOVEMENT`, `STOCK_TAKE`, `STOCK_TAKE_LINE` |
| Security and audit (6) | `APP_USER`, `APP_ROLE`, `ROLE_PERMISSION`, `USER_ROLE`, `LOGIN_HISTORY`, `AUDIT_LOG` |
| Sales (9) | `SALES_ORDER`, `SALES_ORDER_LINE`, `ALLOCATION`, `PICK_LIST`, `PICK_LIST_LINE`, `SHIPMENT`, `SHIPMENT_LINE`, `RETURN_AUTH`, `RETURN_AUTH_LINE` |
| Purchasing (4) | `PURCHASE_ORDER`, `PURCHASE_ORDER_LINE`, `GOODS_RECEIPT`, `GOODS_RECEIPT_LINE` |
| Receivables (4) | `INVOICE`, `INVOICE_LINE`, `PAYMENT`, `PAYMENT_ALLOCATION` |
| Integration and jobs (5) | `EDI_BATCH`, `EDI_MESSAGE`, `JOB_SCHEDULE`, `JOB_LOG`, `REORDER_SUGGESTION` |

80 foreign keys, 40 indexes, 23 CHECK constraints (Jet applies the checks through ADO only, because the ODBC
driver rejects them; the C++ validators enforce the same domains). Only 29 of the tables have seed rows; the
sales, purchasing and receivables tables exist but are empty, so no screen can show orders or invoices yet.

## Build artifacts

Two build profiles share the same sources, and the `.dsp` files are the single source of truth for file lists:

| Profile | Files | Toolset | State |
|---|---|---|---|
| Authentic | `Meridian.dsw` + one `.dsp` per project (`tools/generate_vc6_projects.py`) | VC6 SP5 | Never opened or built |
| Compatibility | `compat/vs2022/Meridian.sln` + `.vcxproj` (`tools/generate_compat_projects.py`) | VS 2022 v143, Win32, MBCS, MFC dynamic | Built and tested on the user's PC |

`MdmsCommon/Compat2001.h` carries the few shims (export macros `MDMS*_API`, `MDMS_EXC_CONST`). Output goes to
`compat/vs2022/bin/<Configuration>/`, with the three DLLs beside the executables. Configuration stays outside the
binaries in `config/MeridianDMS.ini`, located by walking up from the executable folder (`CMdmsConfig::ResolvePath`).
