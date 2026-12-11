# Troubleshooting Guide

First read the last lines printed by the script, then `logs\build-Debug-errors.log` (build) or
`docs\test-results.txt` (tests) or `logs\mdms-YYYYMMDD.log` (application). Rows marked **seen** happened during
this project's own setup; the others are expected failure modes that have not been observed.

| Symptom | Likely cause | Action |
|---|---|---|
| **seen** `Visual Studio is not installed (vswhere.exe not found)` | no Visual Studio or Build Tools | run `scripts\install-tools.ps1` in an Administrator PowerShell |
| **seen** `Microsoft.Cpp.Default.props was not found` / `the C++ build files are missing` | Visual Studio present but the C++ workload is not | Administrator PowerShell: `scripts\repair-tools.ps1` |
| **seen** `Installer exit code: 87` | the installer rejected the command line (old `repair-tools.ps1` called the installed `setup.exe`) | use the current `repair-tools.ps1`, which downloads `vs_BuildTools.exe` |
| `the MFC component is missing` | workload installed without `C++ MFC for latest v143 build tools` | Visual Studio Installer, Modify, Individual components, tick it |
| **seen** `MSB1003: Specify a project or solution file` | arguments lost when the path contains a space or `+` | use the current `build.ps1` (relative paths, real argument list) |
| **seen** `error C1083: Cannot open include file: 'MdmsCommon/Compat2001.h'` | wrong include directory in a generated project | `python tools\generate_compat_projects.py`; current files use `..\..` |
| **seen** `error C2061: syntax error: identifier 'CDataException'` | header not included | include `MdmsCommon/Exceptions/MdmsException.h` |
| `afxwin.h` not found | MFC component missing | see the MFC row above |
| `running scripts is disabled` | PowerShell execution policy | use `powershell -ExecutionPolicy Bypass -File ...` |
| **seen** Setup says "stopped at the first failed step" though step 1 shows OK | old `setup-all.ps1` (output mixed into the exit code) | use the current script |
| `cannot create a Jet database` | Jet 4.0 OLE DB provider missing | scripts relaunch in 32-bit PowerShell; if still missing, install the 32-bit Access Database Engine |
| `FAILED:` lines from `create-database.ps1` | SQL rejected by Jet | send the red lines; the generator rule for Jet is in `tools\generate_sql.py` |
| `data\meridian.mdb already exists` | normal | add `-Force` (setup-all does) |
| `The demo database was not found` (client) | `data\meridian.mdb` missing | run `scripts\create-database.ps1` |
| `Cannot connect to the database` with an ODBC message | missing driver `Microsoft Access Driver (*.mdb)` or a 32/64-bit mismatch (the client is 32-bit) | the connection tries the ACE driver as a fallback; check `odbcad32.exe` (the 32-bit one in `SysWOW64`) |
| `Database is open exclusively` / `could not lock file` | another process has `meridian.mdb` open exclusively, or a stale `meridian.ldb` | close the other program; delete `meridian.ldb` only if nothing is running |
| "Invalid user name or password." | wrong credentials | demo password `Demo#2001` |
| "This account is locked." | 5 failed attempts (`Login.MaxFailures`) | an administrator unlocks it; or reset the database |
| `docs\test-results.txt` shows `FAIL` lines | a test failed | send the file; the failing group and line are printed |
| `MdmsTests.exe` closes at once / "DLL not found" | run outside `bin\Debug` | use `scripts\run-tests.ps1` |
| `63 run` is lower than 63 | a test file is not in the project | regenerate projects (`tools\generate_*_projects.py`) and rebuild |
| Build passes but the number of tests differs after a pull | project files not regenerated | run both generators, then `tools\verify_project.py` |
| `verify_project.py` reports `seed ... (< 600)` | seed volume is below the specification | expected until the seed generator is extended |

Application errors are logged with the component and message; passwords, salts and hashes are never written to the
log. Business events (login, logout, failures, lockouts) are also in `AUDIT_LOG` and `LOGIN_HISTORY`.
