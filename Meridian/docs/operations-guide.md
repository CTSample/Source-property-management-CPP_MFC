# Operations Guide

Meridian is a desktop application over a file database (default) or SQL Server. There is no server process to
start; the optional `MdmsSched.exe` NT service is a scaffold only.

## Scripts

| Task | Command (PowerShell, project root) |
|---|---|
| Install compiler + MFC | `scripts\install-tools.ps1` (Administrator) |
| Repair a Build Tools install lacking C++ | `scripts\repair-tools.ps1` (Administrator) |
| Create or recreate the demo database | `scripts\create-database.ps1 [-Force]` |
| Build | `scripts\build.ps1 [-Configuration Debug\|Release] [-All]` |
| Run unit tests | `scripts\run-tests.ps1 [-Group <name>]` |
| Everything | `scripts\setup-all.ps1` |
| Regenerate project files | `python tools\generate_vc6_projects.py` and `python tools\generate_compat_projects.py` |
| Regenerate SQL and seed | `python tools\generate_sql.py` and `python tools\generate_seed.py` |
| Static verification | `python tools\verify_project.py [--final]` |

Always run all scripts with `powershell -ExecutionPolicy Bypass -File <script>`. The `.bat` launchers named in
older notes do not exist: the authoring environment refuses to create them.

## What happens at application start (implemented in `MdmsClient.cpp`, not yet run)

1. `CMdmsConfig` locates `config\MeridianDMS.ini` by walking up from the executable folder (up to eight levels,
   trying `<dir>\name` and `<dir>\config\name`).
2. `CLogger` opens `logs\` at the configured level and purges files older than `RetentionDays`.
3. `CClientFacade::Connect` opens the database through ODBC (Jet driver first, then the ACE driver).
   A missing file produces a message that names the file and the script that creates it.
4. The sign-in dialog appears. Cancel exits the application.

## Logs

| File | Content |
|---|---|
| `logs\mdms-YYYYMMDD.log` | application log, one file per day, CRLF text, appended |
| `logs\build-<config>.log`, `logs\build-<config>-errors.log` | MSBuild output of the last build |
| `docs\test-results.txt` | output of the last `run-tests.ps1` |

Line format: `2026-12-10 09:12:44 [INFO ] [T0F2C] [admin@WH01] Facade - Connected: Jet 4.0: ...\meridian.mdb`.
Passwords, salts and hashes are never logged. Every statement that fails is logged at ERROR with its SQL text;
statements slower than one second are logged at WARN. Business events (login, lockout, password change) are also
written to `AUDIT_LOG` (`EventType`, `Outcome` of `SUCCESS`, `FAILURE` or `DENIED`). Audit write failures are
logged and swallowed so they cannot undo business work.

## Demo users

Every seeded user has the placeholder password `Demo#2001`; change or remove it before sharing the database.

| User | Role | Default warehouse | Purpose |
|---|---|---|---|
| `clerk1` | ORDER_CLERK | WH01 | order entry (read access to customers, products, stock) |
| `service1` | CUSTOMER_SERVICE | WH01 | customers, returns |
| `whse1` | WAREHOUSE | WH01 | stock adjust/transfer, allocation, shipping, receiving |
| `purch1` | PURCHASING | WH02 | suppliers and purchase orders |
| `credit1` | CREDIT_CONTROL | WH01 | credit, invoices, payments |
| `salesmgr1` | SALES_MANAGER | WH01 | pricing, approvals |
| `auditor1` | AUDITOR | WH01 | read-only plus audit log |
| `admin` | SYSTEM_ADMIN | WH01 | all 31 permissions, user administration |

Passwords are stored as `MD5(salt + password)` in lowercase hex. For the seeded users the salt is the first 16 hex
characters of `MD5("mdms-demo:" + UserName)`; for `admin` that is salt `a2e1f5792d2ba6f6`, hash
`00bbd732bff00ee4b1228166ef31b3af`. Users created later get a random salt from `CryptGenRandom`. MD5 is period
authentic and weak by modern standards (see `known-limitations.md`). The role-to-permission mapping is in
`config\permissions.ini` and the `ROLE_PERMISSION` table.

## Routine settings

* Lockout after `Login.MaxFailures` (5) failed sign-ins; password minimum length `Password.MinLength` (6), at
  least one letter and one non-letter, not equal to the user name.
* Idle sign-out `Session.IdleMinutes` (30), warning `Session.WarnSeconds` (60).
* Credit check and back-order switches, `PO.ApprovalThreshold` (5000.00), `Reorder.CoverDays` (21): 19
  `SYSTEM_PARAMETER` rows, editable by an administrator once the admin screens exist.
* Document numbers come from `NUMBER_SEQUENCE` (`SO`, `QT`, `PK`, `SH`, `IN`, `CN`, `PO`, `GR`, `PY`, `RA`, `C`, `S`)
  through `CNumberingDao::Next`, which re-checks the old value so two users cannot receive the same number.
* To unlock a user today: `UPDATE APP_USER SET IsLocked = False, FailedLogins = 0 WHERE UserName = '...'` against
  the `.mdb`, or recreate the database. The unlock screen is not built.

## Database profiles

Jet (default): a single `.mdb` file; every client opens it directly, so a shared folder works only for a handful of
users. SQL Server 2000 (`Profile=SQLSERVER`): same code, different dialect; **never run**. See `backup-and-restore.md`.
