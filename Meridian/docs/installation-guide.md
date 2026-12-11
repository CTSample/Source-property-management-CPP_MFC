# Installation Guide

Meridian DMS is a **synthetic training and migration-analysis sample, not for production use**. Company names,
addresses and `555` phone numbers are invented. Nothing here claims the application has been installed on the
operating systems named in the original specification (Windows 98/NT 4/2000/XP); the only environment actually
used is the one in the Evidence column below. A shorter step-by-step version for first-time users is in
`docs/GETTING-STARTED.md`.

## 1. Prerequisites

| Item | Requirement | Evidence |
|---|---|---|
| Operating system | Windows 10 or 11 for the compatibility build | the build and tests ran on the author's Windows PC |
| Compiler (compat profile) | Visual Studio 2022 or its Build Tools, workload "Desktop development with C++" (or "C++ build tools") **and** component "C++ MFC for latest v143 build tools (x86 & x64)" | MSBuild 17.14.60 found by `scripts/build.ps1` |
| Compiler (authentic profile) | Visual C++ 6.0 SP5 | **not used**; `.dsp` files never opened |
| Database driver | The 32-bit "Microsoft Access Driver (*.mdb)" ODBC driver and the Jet 4.0 OLE DB provider (part of Windows). Fallback: the Access Database Engine redistributable (32-bit). | database creation and tests ran with the Windows-supplied provider |
| PowerShell | Windows PowerShell 5.1 (preinstalled). The database script relaunches itself in 32-bit PowerShell. | `create-database.ps1` ran OK |
| Python 3 | Only to regenerate project files, SQL and seed data (`tools/*.py`). Not needed to build or run. | author's sandbox |
| Display | Needed by the client application | |

## 2. Install the compiler (once)

In an **Administrator** PowerShell in the Meridian folder:

```
powershell -ExecutionPolicy Bypass -File scripts\install-tools.ps1      # new install (Build Tools + MFC)
powershell -ExecutionPolicy Bypass -File scripts\repair-tools.ps1       # add C++/MFC to an install that lacks it
```

Add `-FullIde` to `install-tools.ps1` for Visual Studio 2022 Community instead of the Build Tools. Expect several
GB and 10-30 minutes. `repair-tools.ps1` downloads Microsoft's `vs_BuildTools.exe` and runs it against the existing
install folder (calling the installed `setup.exe` directly returned exit code 87 on the author's PC).

## 3. Create the demo database

```
powershell -ExecutionPolicy Bypass -File scripts\create-database.ps1 [-Force]
```

Creates `data\meridian.mdb` (Jet 4.0, engine type 5) and runs `database\jet\schema.sql`, `indexes.sql`, `seed.sql`
and `checks-ado.sql` through ADO. It ends with row counts and `Admin password hash check: OK`. An existing file is
kept unless `-Force` is given. Observed result on the author's PC: 134 schema statements, 40 indexes, 920 seed
rows and 23 checks, all without failure.

## 4. Build

```
powershell -ExecutionPolicy Bypass -File scripts\build.ps1 [-Configuration Debug|Release] [-Toolset v142] [-All]
```

Builds `compat\vs2022\MdmsTests.vcxproj` and, through project references, `MdmsCommon`, `MdmsData` and
`MdmsBusiness`. `-All` builds the whole solution (the three scaffold projects are not expected to link). Logs:
`logs\build-<config>.log` and `logs\build-<config>-errors.log`. The script checks for the C++ build files first and
points to `repair-tools.ps1` when they are missing. Output: `compat\vs2022\bin\<Configuration>\`.

## 5. Run the tests

```
powershell -ExecutionPolicy Bypass -File scripts\run-tests.ps1 [-Configuration Debug] [-Group Crypto]
```

Output is saved to `docs\test-results.txt`; exit code 0 means every test passed.

## 6. One step

```
powershell -ExecutionPolicy Bypass -File scripts\setup-all.ps1
```

Runs steps 3 (with `-Force`), 4 and 5 and prints a summary table.

## 7. Configure

`config\MeridianDMS.ini` (CRLF, read with `GetPrivateProfileString`):

| Section / key | Default | Meaning |
|---|---|---|
| `[Database] Profile` | `JET` | `JET` or `SQLSERVER` |
| `[Database] JetFile` | `data\meridian.mdb` | Relative paths are resolved against the folder that holds `config\` |
| `[Database] Server`, `Database`, `IntegratedSecurity` | `(local)`, `Meridian`, `1` | SQL Server profile (never run) |
| `[Database] CommandTimeoutSec` | `30` | Applied to SQL Server only |
| `[Logging] Directory`, `Level`, `RetentionDays` | `logs`, `INFO`, `30` | Log folder, `DEBUG`/`INFO`/`WARN`/`ERROR`, purge age |
| `[Session] IdleMinutes` | `30` | Idle sign-out (the `SYSTEM_PARAMETER` row `Session.IdleMinutes` overrides it once seeded) |
| `[Demo] ShowLoginHint`, `DefaultUser` | `1`, `admin` | Sign-in dialog hint and pre-filled user name |

`config\permissions.ini` is the generated role-to-permission list; the database tables `ROLE_PERMISSION` and
`APP_ROLE` are what the application actually reads.

## 8. Start the application

`MeridianDMS.exe` is **not built yet** (UI in progress). Until it is, "running" the project means steps 3 to 5.
When it exists it will be in `compat\vs2022\bin\Debug\` next to the three DLLs; sign in with a demo user from
`docs/operations-guide.md`.

## 9. SQL Server profile (not tested)

Create an empty database, run `database\sqlserver\schema.sql`, `indexes.sql`, `seed.sql` with `osql -E -i <file>`,
set `Profile=SQLSERVER` and the `[Database]` keys. These scripts were generated from the same definitions as the
Jet ones but **have never been run against SQL Server**.

## 10. Uninstall

Delete the project folder. Nothing is written to the registry, `%windir%` or any other location by the build or
the scripts. The compiler install is separate (Visual Studio Installer > Uninstall).
