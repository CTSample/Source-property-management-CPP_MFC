# Test Plan

Planned and present tests. Nothing in this file states that a test passed; see `test-results.md` and **Results** at
the end.

## 1. Strategy

The project has its own small console runner (`MdmsTests\TestFramework.h`, `TestMain.cpp`): no external test
library, VC6 compatible. Tests register themselves with `MDMS_TEST(Group, Name)`; tests that need a database use
`MDMS_DB_TEST` and run only with the `/db` switch. Run all tests with `scripts\run-tests.ps1` (output saved to
`docs\test-results.txt`), or one group with `-Group Crypto`. Exit code 0 = all passed, 1 = failures.
Manual scenarios cover the client application once it exists.

## 2. Unit tests (automated, present)

63 tests in `MdmsTests\Unit\CommonTests.cpp` and `BusinessTests.cpp`. None touches a database.

| Group | Tests | Subject |
|---|---:|---|
| Validators | 15 | customer, product and order validation: required fields, e-mail, credit limit, tax-exempt certificate, on-hold reason, SKU format, EAN-13 check digit, weight, order lines, discount cap, required date |
| Credit | 7 | credit decision: within limit, exactly at limit, over limit, overdue beyond tolerance, customer on hold, cash customer, negative availability |
| Pricing | 5 | price-list precedence, best quantity break, group discount and cap, unit-of-measure conversion |
| Crypto | 5 | MD5 known vector, seeded `admin` hash equals the generator's, random salt, salt changes hash, password policy |
| Money | 5 | half-away rounding, thousands formatting, parsing with symbols, multiply and round, quantity rounding |
| Util | 5 | trim/upper, split/join, SQL quoting, number parsing, padding/truncation |
| Csv | 4 | escape rules, line round trip, open quote continuing on the next line, file round trip |
| Validation | 4 | EAN-13, SKU, e-mail, postal code |
| Dates | 3 | ISO round trip, end of month including leap year, days between and add |
| Dialect | 3 | Jet and SQL Server literals, NULL handling and quoting, profile and ODBC date parsing |
| Entities | 2 | order recalculation, reset restores defaults |
| Config, Exceptions, Hub, Logger, Order | 1 each | INI line parsing, exception description and kind, event hub subscribe/publish, log line layout, order totals |

## 3. Database tests (planned, `MDMS_DB_TEST`, `/db` switch)

Not written yet. They need `data\meridian.mdb` (`scripts\create-database.ps1`).

| ID | Test |
|---|---|
| D-1 | Connect with the Jet profile; `SELECT COUNT(*)` on `PRODUCT` returns 57 |
| D-2 | `CAuthService::Login` as `admin` / `Demo#2001` succeeds; permission count is 31 |
| D-3 | Wrong password increments `FailedLogins`; the fifth failure locks the account |
| D-4 | `CUserDao::GetCredentials` and `LoadPermissions` return the seeded role data |
| D-5 | `CNumberingDao::Next("ORDER")` returns `SO001001`, then `SO001002` |
| D-6 | `CAuditDao::Write` row can be counted back by entity key |
| D-7 | `CCustomerDao::Search` and `CProductDao::Search` with prefix and contains patterns |
| D-8 | `CStockDao::ApplyDelta` and `AddMovement` keep `OnHand` equal to `SumMovements` |
| D-9 | `CDbTransaction` rollback restores the previous value (when the driver supports transactions) |
| D-10 | `CClientFacade::LoadGrid` for every `EGridKind` returns rows and the expected column count |

## 4. Acceptance scenarios (manual, client application)

The client application is under construction; these apply once it builds.

| # | Scenario | Suggested user |
|---|---|---|
| 1 | Start with no database file and read the "create the database" message | none |
| 2 | Sign in as `admin`; the dashboard shows 25 customers, 57 products, 3 warehouses, 8 users | `admin` |
| 3 | Wrong password shows a generic message; the fifth wrong password locks the account | `clerk1` |
| 4 | Customers screen: filter by name prefix; open detail and read the credit decision | `clerk1` |
| 5 | Products screen: filter by SKU and by barcode; open detail and read stock by warehouse | `clerk1` |
| 6 | A user without `ADMIN_USER` cannot open Users (menu disabled or access-denied message) | `clerk1` |
| 7 | Auditor opens Audit log and Login history; sees the sign-ins made above | `auditor1` |
| 8 | Change password, sign out, sign in with the new password | any |
| 9 | Customer `C1008` (on hold) shows the hold reason and the decision "Customer is on hold or inactive" | `service1` |
| 10 | Idle timeout signs the user out after the configured minutes | any |

## 5. Script checks

| Check | Command |
|---|---|
| Database creation | `scripts\create-database.ps1 -Force` (expect 134 / 40 / 920 / 23 ok, admin hash OK) |
| Build | `scripts\build.ps1` (expect `BUILD OK`) |
| Tests | `scripts\run-tests.ps1` (expect `ALL TESTS PASSED`) |
| All three | `scripts\setup-all.ps1` |
| Compiler install and repair | `scripts\install-tools.ps1`, `scripts\repair-tools.ps1` (Administrator) |

## 6. Static checks

`python tools\verify_project.py [--final]` checks project files, includes, layering, VC6-style code, placeholders,
syntax balance, seed volume, docs and metric floors. It does not compile anything. In phase mode it reports the
seed-volume shortfalls as errors and the missing final docs as warnings.

## 7. Results

See `test-results.md` for what was actually run. Not executed so far: database tests, acceptance scenarios, the
Visual C++ 6.0 build, the SQL Server profile.

| Area | Executed? | Pass/Fail counts | Date | Environment | Notes |
|---|---|---|---|---|---|
| Unit tests | yes | 62 passed, 1 failed on first run; all 63 reported passing after the test fix | 2026-12-10 | VS 2022 Build Tools, Win32 Debug | reported by the project owner |
| Database tests | no | | | | not written |
| Acceptance scenarios 1-10 | no | | | | client not built yet |
| Script checks | partly | database, build, tests ran through `setup-all.ps1` | 2026-12-10 | owner's PC | install/repair scripts also ran |
