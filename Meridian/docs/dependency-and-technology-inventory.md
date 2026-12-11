# Dependency and Technology Inventory

Meridian DMS has **no third-party libraries**: every dependency is part of Windows, the Microsoft C++ toolset, or a
developer-side tool. Nothing is bundled in a `lib\` folder.

## Runtime and build technologies

| Technology | Version / profile | Used for | Evidence |
|---|---|---|---|
| C++ language | C++98 style (no `auto`, `nullptr`, lambdas, `std::`, range-for) | all code | `tools\verify_project.py` check 6 enforces it |
| MFC | 4.2 profile (VC6 SP5); built as **MFC 14.x, dynamic** in the compatibility profile | CString, collections, dialogs, ODBC classes | `StdAfx.h`, `<UseOfMfc>Dynamic` in `compat\vs2022\*.vcxproj` |
| Character set | ANSI / MBCS (no Unicode) | all code | `_MBCS` in the project definitions |
| MFC extension DLLs | `AfxInitExtensionModule`, `_AFXEXT` | MdmsCommon, MdmsData, MdmsBusiness | `MdmsCommon.cpp`, `MdmsData.cpp`, `MdmsBusiness.cpp` |
| MFC ODBC classes | `CDatabase`, `CRecordset` | data access | `MdmsData\Connection`, `MdmsData\Recordsets` |
| ODBC | ODBC 3.x Driver Manager (part of Windows) | database access | `odbc32.lib` |
| Jet 4.0 / Access 2000 `.mdb` | engine in Windows (32-bit only); ODBC driver `Microsoft Access Driver (*.mdb)`, fallback `(*.mdb, *.accdb)` | default demo database | `DbConnection.cpp`, `config\MeridianDMS.ini` |
| SQL Server 2000 | T-SQL profile | alternate database (untested) | `database\sqlserver\*.sql`, `CSqlDialect` |
| Windows CryptoAPI | `CryptAcquireContext`, `CALG_MD5`, `CryptGenRandom` | salted MD5 password hashes | `Crypto.cpp`, `advapi32.lib` |
| OLE automation types | `COleCurrency`, `COleDateTime` | money and dates | `MdmsUtil.cpp`, `oleaut32.lib` |
| `GetPrivateProfileString` family | Win32 | INI configuration | `MdmsConfig.cpp` |
| Win32 critical sections | `CCriticalSection`, `CSingleLock` | logger, event hub, session singletons | `afxmt.h` |
| MSBuild | 17.14 (Visual Studio 2022 Build Tools) | build | `scripts\build.ps1`, observed in the first build log |
| MSVC platform toolset | v143, Win32 (x86), Debug | build | `compat\vs2022\*.vcxproj` |
| Windows PowerShell | 5.1 (32-bit host for the database step) | scripts | `scripts\*.ps1` |
| ADOX / ADO (COM) | `ADOX.Catalog`, `ADODB.Connection` with `Microsoft.Jet.OLEDB.4.0` | `create-database.ps1` creates the `.mdb` and runs the SQL | `scripts\create-database.ps1` |
| Python | 3.x | developer tooling only (generators, verifier); not needed to build or run | `tools\*.py` |
| Visual C++ 6.0 SP5 | the **authentic** target | `.dsw` / `.dsp` project files | **not available; never built** |

## Third-party libraries

| Artifact | Version | Purpose | Bundled? |
|---|---|---|---|
| none | | | |

The optional "Microsoft Access Database Engine" redistributable (ACE) is an external Microsoft component that is
only needed if the Windows Jet driver is missing. It is not supplied.

## Tool-installed components (developer PC only)

| Item | How it gets there | Size (approx.) |
|---|---|---|
| Visual Studio 2022 Build Tools with the C++ workload (`VCTools`) and `C++ MFC for latest v143 build tools` | `scripts\install-tools.ps1` or `scripts\repair-tools.ps1` (downloads `vs_BuildTools.exe` from `aka.ms`) | several GB |
| Windows SDK | pulled in by the workload (`--includeRecommended`) | included above |

## Components versus infrastructure

| Item | Type | Notes |
|---|---|---|
| `MdmsCommon.dll`, `MdmsData.dll`, `MdmsBusiness.dll` | application components (libraries) | loaded into each client process |
| `MdmsTests.exe` | test component | console program |
| `MeridianDMS.exe` | application component | the MFC client; **in progress** |
| `MdmsPriceBook.exe`, `MdmsAdmin.exe`, `MdmsSched.exe` | application components | **scaffolds only** |
| Database (`meridian.mdb` or SQL Server) | infrastructure dependency | co-location is a deployment decision |
| ODBC drivers, CryptoAPI, MFC runtime DLLs | infrastructure dependencies | part of Windows / the Visual C++ redistributable |

## Network dependencies

See `network-and-firewall-matrix.md`: none in the default Jet profile; SMB 445 for a Jet file on a share; TCP 1433
for SQL Server; outbound HTTPS 443 on the build PC for the compiler download.
