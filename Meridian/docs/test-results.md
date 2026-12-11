# Meridian DMS test results

## Test run

Date: 2026-12-10
Environment: Windows PC of the project owner; Visual Studio 2022 Build Tools (MSBuild 17.14, platform toolset
v143, MFC 14.x dynamic), **Win32 Debug**, ANSI/MBCS, through the generated `compat\vs2022` projects.
Framework: the project's own `MdmsTests` runner (`TestFramework.h`); no external test library.
This was run with the modern toolset only. It has **not** been run with Visual C++ 6.0.

The results below were reported by the project owner from their console output. The build and test log files are
`logs\build-Debug.log`, `logs\build-Debug-errors.log` and `docs\test-results.txt` on that PC.

### Commands (run from the project root)

```
powershell -ExecutionPolicy Bypass -File scripts\create-database.ps1 -Force
powershell -ExecutionPolicy Bypass -File scripts\build.ps1
powershell -ExecutionPolicy Bypass -File scripts\run-tests.ps1
(or all three:  scripts\setup-all.ps1)
```

### Final results

| Group | Tests | Failed |
|---|---:|---:|
| Validators | 15 | 0 |
| Credit | 7 | 0 |
| Crypto | 5 | 0 |
| Money | 5 | 0 |
| Pricing | 5 | 0 |
| Util | 5 | 0 |
| Csv | 4 | 0 |
| Validation | 4 | 0 |
| Dates | 3 | 0 |
| Dialect | 3 | 0 |
| Entities | 2 | 0 |
| Config, Exceptions, Hub, Logger, Order | 1 each (5) | 0 |
| **Total** | **63** | **0** |

* First run: `63 run, 62 passed, 1 failed`; the failure was `Order.RecalculateTotals` (see below). After the test
  was corrected, the project owner reported that all 63 tests pass. (The corrected run's console output was
  described, not attached; `docs\test-results.txt` on the owner's PC is the record.)
* `create-database.ps1`: 134 schema statements, 40 index statements, 920 seed rows and 23 CHECK constraints
  executed with 0 failures; row counts WAREHOUSE 3, CUSTOMER 25, PRODUCT 57, STOCK_LEVEL 133, APP_USER 8,
  APP_ROLE 8, ROLE_PERMISSION 104; `Admin password hash check: OK`.
* Not covered by any test: every database-facing C++ class (DAOs, `CDbConnection`, `CAuthService`,
  `CClientFacade`), the MFC client, the VC6 build, the SQL Server profile, and the `.dsp` files.

### Defects found by building and testing, and fixed

1. **Generated project include paths** pointed one folder too high (`..\..\..`), so `MdmsCommon/Compat2001.h` was not
   found. Fixed in `tools\generate_compat_projects.py` and the `.vcxproj` files regenerated.
2. **`MdmsData\Dao\UserDao.cpp`** used `CDataException` without including `MdmsException.h` (compiler error C2061).
   Fixed. A header-dependency check was added to the author's review afterwards and found no other case.
3. **Build tools install** requested the full-IDE workload id for Build Tools, so the C++ workload was missing
   (`Microsoft.Cpp.Default.props` not found). `install-tools.ps1` was corrected and `repair-tools.ps1` added; it
   ran with exit code 0 on the owner's PC.
4. **`Order.RecalculateTotals`**: `COleCurrency(2, 50)` is 2.0050 (the second argument is in 1/10000 units), so
   the subtotal was 20.05 instead of 25.00. This was a **test** defect, not a defect of the order calculation.
   The same mistake in `Credit.OverLimitRefused` (`COleCurrency(4000, 1)`) passed by accident and was corrected too.
5. **`setup-all.ps1`** returned the child script's output together with its exit code, so a successful step was
   treated as failed and hid its messages. Fixed.
6. **`build.ps1`** handed MSBuild an empty argument list (it used the automatic `$args`) and used full paths
   containing a space and `+`. Fixed by passing the real list and using relative paths.

### Defects found by reading, before they could run (not observed as failures)

* `CUserEntity` held a `CStringArray` without copy operators; explicit copy constructor and assignment added.
* `CDbResult` read each column more than once, which forward-only cursors and the Jet driver reject; it now reads
  each row once and caches it.
* The five singleton and file-owning classes were made explicitly non-copyable.

### Harness notes (not source defects)

* `MdmsTests.exe` must run from `compat\vs2022\bin\Debug\`, where the three DLLs sit next to it;
  `scripts\run-tests.ps1` does this.
* The framework registers tests with static initialisers; a test file that is not in the project is silently not run.
  The expected count is 63.
