# Build progress (honest status)

## Observed on the user's Windows PC (VS 2022 Build Tools, v143, Win32 Debug)
- Database creation (`create-database.ps1`): OK - 134 schema statements, 40 indexes, 920 seed rows, 23 checks, admin hash check OK.
- Build of MdmsCommon, MdmsData, MdmsBusiness, MdmsTests with the compat profile: **OK** after fixing (1) include paths in the generated vcxproj, (2) a missing include in UserDao.cpp.
- Unit tests: **62 of 63 passed**. The one failure (`Order.RecalculateTotals`) was a test bug (`COleCurrency(2, 50)` is 2.0050, not 2.50); the test was corrected and needs a re-run to confirm.
- NOT verified: authentic VC6 SP5 build (`.dsp`), SQL Server profile, anything that needs a database connection from C++ (DAOs, services) - no database tests exist yet.

## Done
- Phase 0: eight project scaffolds, `.dsw`/`.dsp`, compat `.sln`/`.vcxproj`, static verifier.
- Phase 1a: schema (54 tables, 80 FKs, 40 indexes) for SQL Server 2000 and Jet 4.0; seed generator (29 tables, 920 rows).
- Phase 1b: MdmsCommon - constants, messages, errors, exceptions, utilities, CryptoAPI MD5, logger, INI config, CSV, event hub, core entities.
- Phase 2: MdmsData - dialect, connection + transaction scope, generic result reader, DAOs for users, parameters, numbering, audit, customers, products, stock.
- Phase 3 (partial): MdmsBusiness - session, permission checker, audit and auth services, validators, credit policy, pricing rules. MdmsTests - framework, runner, 63 unit tests.

- Setup: `scripts/*.ps1` (create-database, build, run-tests, setup-all) and `docs/GETTING-STARTED.md`. Not executed on Windows. `.bat` launchers could not be created in this environment.
- Fixes this session: Jet DDL no longer emits `NULL` after nullable column types (Jet rejects it); Jet seed booleans are `True`/`False`.

- Client application (MdmsClient): application class, modal sign-in, forced password change, MDI main window with menus, status bar (user, roles, database, clock) and idle sign-out, dashboard, one reusable list view for 7 screens, detail / find / about dialogs. **Written, not yet compiled or run.** Data comes only through `CClientFacade` (business tier).
- Docs: the 10-document set (architecture, installation, operations, backup, network, dependencies, limitations, test plan, test results, troubleshooting) in `docs/`.

## Not done (spec phases 3-8)
Remaining services (customer/product/pricing/inventory/order/allocation/fulfilment/purchasing/invoice/receivables/admin), EDI, reports, most UI (MdmsClient has 1 dashboard, 7 list screens and 5 dialogs of the spec's 60+ surfaces), MdmsPriceBook, MdmsAdmin, MdmsService, installer, help, most docs, remaining seed volume (spec floors: 600 products, 400 orders, ...), integration tests.

## Size (lines of .cpp/.h)
| Project | Lines |
|---|---|
| MdmsCommon | 2616 |
| MdmsData | 2035 |
| MdmsBusiness | 1022 |
| MdmsTests | 1023 |
| MdmsClient | 42 |
| MdmsPriceBook | 41 |
| MdmsAdmin | 40 |
| MdmsService | 37 |
| **Total** | **6856** |

Spec target is about 15,000 lines of meaningful code; this is a fraction of it.

## Known risks (unverified because nothing was compiled)
- Header/DLL export details, MFC `CRecordset::GetFieldValue` usage and VC6-specific behaviour are untested.
- Demo seed is smaller than the spec floors; `verify_project.py --final` will fail.
- Jet SQL syntax in generated DDL not run against a real engine.

## Next step
Open `compat/vs2022/Meridian.sln` or `Meridian.dsw` on Windows, build MdmsCommon -> MdmsData -> MdmsBusiness -> MdmsTests, fix compiler errors, run `MdmsTests.exe`.
