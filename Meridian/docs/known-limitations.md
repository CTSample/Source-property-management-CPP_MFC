# Known Limitations and Untested Claims

## Scope
* Synthetic training sample for an application-modernisation exercise; not for production. All people, companies,
  phone numbers (555) and e-mail addresses (`*.example`) are fake.
* Demo password `Demo#2001` is shared by all eight seeded accounts. The hash is `MD5(salt + password)` with a salt
  derived from the user name (`MD5("mdms-demo:" + user)`, first 16 hex characters). MD5 is period-authentic (2001)
  and weak by modern standards; new users get a random salt.
* Business functionality is a **partial slice**: schema (54 tables), reference/customer/product/stock/security
  data access, validators, credit and pricing rules, login with lockout, and audit. Order entry, allocation,
  shipping, purchasing, invoicing, payments, EDI, reports, and most screens are not built (see `build-progress.md`).

## Compatibility claims that are NOT verified
* **Visual C++ 6.0 SP5 / MFC 4.2.** The sources are written in that style and checked statically
  (`tools\verify_project.py`), but they were only ever compiled with Visual Studio 2022 Build Tools (MSVC v143,
  MFC 14.x, Win32 Debug) through the generated `compat\vs2022` projects. The `.dsw` / `.dsp` files have never been
  opened in VC6.
* **Release configuration, 64-bit, Unicode:** not built. The compatibility projects are Win32 / MBCS only.
* **Windows 2000 / XP / Server 2003:** nothing was run on them; the observed environment is a current Windows PC.
* **SQL Server 2000:** the DDL and dialect switch exist, but no SQL Server was available. `database\sqlserver\*.sql`
  and the `SQLSERVER` profile have never been executed.
* **Jet over a network share:** not tested; concurrency behaviour is Jet's, not ours.
* **Jet CHECK constraints** are in `database\jet\checks-ado.sql` and only apply through ADO/OLE DB. The ODBC driver
  rejects them, so on the Jet profile status domains are enforced in C++ (validators) and by that script, not by
  every access path.
* **Data-access code against a live database from C++:** the DAO classes, the login service, and the facade have
  not been exercised by an automated test. The 63 unit tests cover pure logic only (no database). The Jet SQL was
  executed by the PowerShell database script, not by the C++ DAOs. The first sign-in from the client will be their
  first real run.
* **Code written after the last observed build** (the `ClientFacade` class, configuration search-path change, the
  no-transaction handling and ACE-driver fallback in `CDbConnection`, `CMdmsSession::GetRolesText`, the
  `CUserEntity` copy operators, and the client project) has **not been compiled yet**.
* `scripts\*.ps1` were run on one PC; `install-tools.ps1` installed the tools but initially requested the wrong
  workload, which `repair-tools.ps1` corrected. No `.bat` files exist (the authoring environment blocks them).

## Functional and operational
* `CDbResult` fetches every column as text and treats NULL and an empty string alike; no current table depends on
  the difference.
* `CNumberingDao::Next` re-reads and compares the sequence value instead of locking; on the Jet profile
  transactions are used only if the driver reports it can transact.
* One connection per UI thread; no connection pool. Worker threads (planned for the scheduler) would each open
  their own connection.
* No encryption of the database file or of ODBC traffic. The `.mdb` is readable by anyone with file access; the
  password hashes and salts are inside it.
* Account lockout and audit rows are written, but lockout state is stored in the same database the user can reach
  by file access.
* Logging is plain daily text files (`logs\mdms-YYYYMMDD.log`); no shipping, no Windows Event Log.
* Seed data are far below the specification's targets (25 customers vs 150, 57 products vs 600, no orders,
  invoices, payments or EDI messages), so `verify_project.py --final` fails on 17 seed checks by design until the
  seed generator is extended.
* Documents in this folder describe the intended full design in places marked "planned" or "design"; the
  corresponding code may not exist yet.
* The `inventory\`, `help\`, `setup\` folders and the `docs\catalog` / `docs\reports` deliverables of the
  specification are empty or not started.
