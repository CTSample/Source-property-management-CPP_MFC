---
name: legacy-cpp-mfc-2001-app-builder
description: Step-by-step build specification that lets an AI coding agent generate a complete, realistic, enterprise-style Windows desktop application using the C++ / MFC technology of the year 2001 (Visual C++ 6.0 SP5, MFC 4.2 / MFC42.DLL, Win32, ODBC 3.x + ADO 2.6, SQL Server 2000 / Jet 4.0, Windows 2000) - "Meridian DMS", a wholesale distribution, inventory and order management system - as the SOURCE application for later C++/MFC to React + REST API migration analysis.
---

# Meridian DMS (C++ / MFC, 2001) — Full Application Build Specification

**Document type:** Software project specification, implementation brief and agent skill file
**Application profile:** Windows desktop thick client, 2-tier client/server with layered MFC Extension DLLs, plus a Windows NT background service and file-based integration
**Primary UI technology:** C++ with Microsoft Foundation Classes **MFC 4.2 (Visual C++ 6.0, `MFC42.DLL`)** — Win32 resources (`.rc`), ClassWizard-style message maps, Document/View
**Technology year:** **2001** — every tool, library, runtime, API and idiom in the application must have been available and in common enterprise use in 2001 (see §3)
**Target implementation size:** approximately **15,000 lines of original C++ code** (acceptable range 12,500–18,000 non-blank, non-comment lines; excluding generated, third-party and resource files)
**Purpose:** Build a realistic synthetic 2001-era legacy application for application discovery, architecture and complexity analysis, UI/business/data dependency mapping, and later migration to React (frontend) + REST APIs (backend).

> **Scope boundary.** This skill generates the **legacy C++/MFC application only**. Do **not** start the React / REST migration. The only migration-related work required is making the legacy application *analysable*: clean but realistic layering, catalogs, traceability matrix and metrics reports (§16, §20, §23).

---

## 0. How an agent must use this document

1. Read the whole document before writing any file. Sections 1, 3, 4, 18, 19 and 21 are binding rules.
2. Create a task list that mirrors the phases in §19. Keep `docs/build-progress.md` updated (phase, files written, open issues). If interrupted or context-compacted, re-read this spec and that file, then continue — never restart from scratch.
3. Work **phase by phase**; each phase must leave the repository passing the static verifier (§18.2) and, where a Windows build environment exists, compiling (§18.3).
4. Use **generator scripts** (Python, stored in `tools/`) only for repetitive *structural* artefacts: `.dsw/.dsp`, the compatibility `.sln/.vcxproj`, `resource.h` from the ID registry, seed data, catalogs, metrics, HTML reports. Never generate or pad C++ business/UI logic; it must be hand-authored and meaningful.
5. Write each file once, correctly; re-read only when the verifier or compiler reports a defect in it.
6. Be truthful about verification. Visual C++ 6.0 and MFC cannot run in a Linux/macOS sandbox. Never claim “builds successfully” without an observed build log with 0 errors (§3.7, §22).

---

## 1. Instructions to the implementation agent

Build the complete application described here as a coherent, compilable Visual C++ workspace. Do **not** produce only a design document, UI mock-up, tutorial, isolated snippets, or pseudocode.

### 1.1 Mandatory delivery expectations

1. Deliver a complete source repository: VC6 workspace (`.dsw`) and project files (`.dsp`), ClassWizard database (`.clw`), `.cpp`, `.h`, `.rc`, `resource.h`, `res\*.rc2`, icons/bitmaps/toolbar bitmaps/cursors, `.def` files for DLLs, SQL scripts (SQL Server 2000 and Jet 4.0 dialects), `.ini` configuration, `.reg` registry template, HTML Help project sources, Inno Setup installer script, batch scripts, tests, documentation, `README.md` — **plus** a generated *compatibility build profile* (`.sln` + `.vcxproj`) so the same unchanged sources compile with a current Visual Studio (§3.6).
2. Use **genuine MFC 4.2 / VC6-era MFC**: `CWinApp`, `CMDIFrameWnd`, `CMDIChildWnd`, `CFrameWnd`, `CDocument`, `CView`, `CFormView`, `CListView`, `CTreeView`, `CScrollView`, `CSplitterWnd`, `CDialog`, `CPropertySheet`/`CPropertyPage`, `CToolBar`, `CReBar`, `CStatusBar`, `CDialogBar`, `CListCtrl`, `CTreeCtrl`, `CTabCtrl`, `CDatabase`, `CRecordset`, `CArchive`… Do **not** emulate MFC with any other framework, and do **not** use post-2001 MFC classes (§3.4).
3. Target roughly **15,000 LOC** of meaningful C++ (§15). Do not inflate with duplicated code, comment padding, empty handlers, dead code or artificially split statements.
4. **No placeholders.** Forbidden in delivered source: `TODO`, `FIXME`, “not implemented”, empty message handlers (other than ClassWizard-generated overrides that call the base class *and* do more), handlers that only show a message box, stub services returning constants. The verifier greps for these.
5. Every menu item, toolbar button, navigator-tree node and dialog button must be wired to working behaviour.
6. Implement real end-to-end workflows: *Dialog/View → message-map handler → Business service (MdmsBusiness.dll) → Data-access object (MdmsData.dll) → ODBC/ADO → database*, with audit and error handling.
7. Support **two database profiles through the same data-access code**: **Jet 4.0 / Access 2000 `.mdb`** (default “standalone/demo” profile, created automatically) and **Microsoft SQL Server 2000** (“enterprise” profile). Business services must not know which is active.
8. Use **synthetic data only**: fictional companies, people, addresses (`example.com` e-mail, 555 phone numbers). No real credentials or endpoints.
9. Keep a single, consistent **resource ID registry** (§9.8): a mismatch between `.rc`, `resource.h` and code is a build break.
10. Provide analysis assets: screen catalog, control inventory, message-map catalog, menu-command catalog, class catalog, dependency matrix, service-API catalog, legacy-pattern register, traceability matrix, technology inventory, and the two HTML reports (`tech-stack-report.html`, `project-summary.html`) generated from the actual source tree.
11. Document every deviation, simplification or untested claim in `docs/known-limitations.md`.

### 1.2 Non-goals

- No React, REST, web, .NET, Java, C#, COM+ server components, or cloud components in the application.
- No post-2001 Microsoft technologies in the application source (no MFC 7+ classes, no .NET, no ATL 7, no `strsafe.h`, no visual-styles dependency, no `CDialogEx`, no Feature Pack).
- No commercial third-party libraries or ActiveX controls (no Crystal Reports, Stingray, Dundas, Codejock, Farpoint Spread, MSFlexGrid). Their 2001 use is acknowledged in §3.5 as *out of scope* so the project builds without licences.

---

## 2. Application overview

### 2.1 Product identity

| Item | Value |
|---|---|
| Product name | **Meridian DMS** |
| Full name | Meridian Distribution Management System — Customers, Inventory, Sales Orders, Purchasing and Invoicing |
| Short name / code prefix | MDMS (C++ class prefix `C`, module file prefix `Mdms`) |
| Fictional owner | Meridian Supply Co. (fictional regional wholesale distributor of industrial and office supplies, 4 warehouses, ~60 users) |
| Version | 3.2 (`VERSIONINFO` 3.2.0.410) |
| Fictional release | Q3 2001 (v1.0 in 1998, v2.0 in 1999 with SQL Server 7 support, v3.0 in 2000, v3.2 in 2001 with EDI import and the scheduler service) |
| Business domain | Wholesale distribution: order-to-cash and procure-to-pay |
| Application style | Win32 MDI thick client talking directly to the database through ODBC (2-tier), layered into MFC Extension DLLs; NT service for unattended jobs; flat-file EDI drop folder; SDI offline price-book tool for field sales laptops; dialog-based admin utility |
| Users | Order-entry clerks, customer-service reps, warehouse staff, purchasing agents, credit controllers/accounts-receivable clerks, sales managers, system administrators |

### 2.2 Business purpose

Meridian DMS runs the distributor’s daily operations: maintain customers (credit limits, ship-to addresses, contacts) and suppliers; maintain a hierarchical product catalogue with units of measure, price lists and discount rules; track stock per warehouse and bin; take sales orders (quote → order → allocation → pick → ship → invoice), handle back-orders and returns; raise purchase orders and receive goods; issue invoices, record payments and produce customer statements and aged-debt reports; import customer orders from EDI flat files; suggest re-orders nightly; export invoice batches to the (external, fictional) accounting system; administer users, roles, parameters, periods and the audit trail.

The application is fictional and intended only for software-engineering and migration testing.

### 2.3 Executables, DLLs and projects in the workspace

| VC6 project | Output | Type / MFC style | Responsibility |
|---|---|---|---|
| `MdmsCommon` | `MdmsCommon.dll` + `.lib` | **MFC Extension DLL** (`_AFXEXT`) | Domain/value classes (`CObject`-derived, `DECLARE_SERIAL`), constants, exceptions, logger, INI/registry config, string/date/money utilities, CSV, CryptoAPI hashing, event broadcaster |
| `MdmsData` | `MdmsData.dll` + `.lib` | MFC Extension DLL | Data-access layer: connection manager (`CDatabase`), `CRecordset`-derived classes, DAO classes (`C*Dao`), SQL dialect adapter (Jet vs. SQL Server), transaction scope, ADO 2.6 helper |
| `MdmsBusiness` | `MdmsBusiness.dll` + `.lib` | MFC Extension DLL | Business services, rules, workflows, pricing engine, allocation engine, numbering, security/permissions, audit service, report data builders |
| `MdmsClient` | `MeridianDMS.exe` | **MDI** Document/View application (`CMDIFrameWnd`, multiple `CMultiDocTemplate`s, splitter windows, dialog bar navigator, modal/modeless dialogs, property-sheet wizards, print preview, OLE drag-and-drop) | Main operational client |
| `MdmsPriceBook` | `MdmsPriceBook.exe` | **SDI** Document/View (`CFrameWnd`, `CListView`, `Serialize` to `.mpb` files, shell file association, print preview, MRU list) | Offline price book for field sales; exports quote requests (`.mqr`) imported by the client |
| `MdmsAdmin` | `MdmsAdmin.exe` | **Dialog-based** (`CDialog` main window with `CTabCtrl` pages) | Installs/creates the Jet database or configures SQL Server, creates the ODBC System DSN (`SQLConfigDataSource`), runs schema and seed scripts, tests connections, browses parameters, controls the NT service |
| `MdmsService` | `MdmsSched.exe` | **Windows NT service** (Win32 Service Control Manager API + MFC core via `AfxWinInit`; `/install`, `/remove`, `/console` switches) | Scheduler: EDI inbound polling, back-order allocation, re-order suggestions, nightly invoice export, stock snapshot, job log |
| `MdmsTests` | `MdmsTests.exe` | Console, MFC core (`AfxWinInit`), dependency-free harness | Unit and integration tests; exit code = failures |

---

## 3. Technology stack — year 2001 baseline (authoritative)

### 3.1 Complete technology inventory

Every row below is mandatory unless marked *optional*. Versions are the 2001 baseline the source must target.

| Area | Technology (2001) | Version / detail | Where it appears |
|---|---|---|---|
| Language | C++ as implemented by **Microsoft Visual C++ 6.0** (C++98 subset; compiler `_MSC_VER == 1200`) | VC6 + **Service Pack 5** (March 2001) | All projects |
| IDE / build | **Microsoft Visual Studio 6.0** — Developer Studio (`msdev.exe`), workspace `.dsw`, projects `.dsp`, exported NMAKE `.mak` (optional), ClassWizard `.clw` | 6.0 SP5 | `Meridian.dsw`, `*/ *.dsp`, `*.clw` |
| Application framework | **MFC 4.2** (MFC 6.0 headers; `_MFC_VER == 0x0600`), shared DLL (`_AFXDLL`) | `MFC42.DLL` / `MFC42D.DLL`, `MFCO42.DLL` (OLE), `MFCD42.DLL` (DB), `MFCN42.DLL` | All projects |
| C/C++ runtime | Microsoft C runtime, multithreaded DLL (`/MD`, `/MDd`) | `MSVCRT.DLL`, `MSVCP60.DLL` (only if STL used) | All projects |
| Platform SDK | Win32 API — Platform SDK (Nov 2001 / VC6 headers), `WINVER=0x0500`, `_WIN32_WINNT=0x0500`, `_WIN32_IE=0x0501` | Windows 2000 level | `StdAfx.h` |
| Character set | **MBCS / ANSI** (`_MBCS`) — VC6 AppWizard default, needed for Windows 98/ME support; all code `TCHAR`-clean so a `_UNICODE` build also compiles | — | All projects |
| Common controls | `COMCTL32.DLL` **5.81** (IE 5.x / Windows 2000) — list view report mode, tree view, tab, date-time picker, month calendar, rebar, progress, up-down, header, image lists, tooltips; **no** v6 visual-styles manifest | 5.81 | Client, PriceBook, Admin |
| Rich edit | `RICHED20.DLL` (Rich Edit 2.0/3.0) via `AfxInitRichEdit()`/`CRichEditCtrl` | 3.0 on Windows 2000 | Order notes, receipts preview |
| OLE / COM | OLE 2 via MFC (`AfxOleInit`, `COleDataSource`, `COleDropTarget`) for drag-and-drop and clipboard; COM client for ADO | OLE32 | Client, Service |
| Data access — primary | **ODBC 3.51** via MFC database classes `CDatabase`, `CRecordset` (`RFX_*`, dynaset/snapshot, `CDBException`) and raw ODBC API (`SQLExecDirect`, `SQLPrepare`, `SQLBindParameter`) | ODBC Driver Manager 3.520 (MDAC 2.6) | MdmsData |
| Data access — secondary | **ADO 2.6** via `#import "msado15.dll" no_namespace rename("EOF","adoEOF")` (`_ConnectionPtr`, `_CommandPtr`, `_RecordsetPtr`, `_com_error`) | MDAC **2.6 SP1** (2001) | MdmsData `CAdoHelper`, used by MdmsService for bulk EDI import and exports |
| Database — enterprise | **Microsoft SQL Server 2000** (Standard Edition, SP1), T-SQL, stored procedures, triggers, `IDENTITY`; ODBC driver “SQL Server” (`SQLSRV32.DLL` 2000.80), OLE DB provider `SQLOLEDB.1` | 8.00.384 (SP1) | `database/sqlserver/*.sql` |
| Database — standalone | **Microsoft Jet 4.0** (Access 2000 `.mdb`), ODBC driver “Microsoft Access Driver (*.mdb)” (`ODBCJT32.DLL`), OLE DB provider `Microsoft.Jet.OLEDB.4.0` | Jet 4.0 SP5 | `database/jet/*.sql`, `data\MeridianDMS.mdb` (created at install) |
| Connectivity | ODBC **System DSN** `MeridianDMS` (created by `MdmsAdmin` via `SQLConfigDataSource`), TCP/IP Net-Library port **1433** or Named Pipes `\\server\pipe\sql\query` for SQL Server; Jet over a Windows file share (SMB) | — | `config\MeridianDMS.ini`, Admin tool |
| Security primitives | Application users/roles in the database; passwords **salted MD5 via Windows CryptoAPI** (`CryptAcquireContext`, `CryptCreateHash(CALG_MD5)`) — authentic 2001 practice, documented as weak; optional Windows NT integrated login (`GetUserName`) | CryptoAPI 2.0 | MdmsCommon `CCrypto`, MdmsBusiness `CAuthService` |
| Concurrency | `AfxBeginThread` worker threads, `CCriticalSection`, `CEvent`, `CSingleLock`, `PostMessage` to UI | — | Client (long reports, EDI preview), Service |
| Inter-process | `WM_COPYDATA`, registered window messages, named mutex (single instance), `CreateProcess`, `ShellExecute` | — | Client ↔ PriceBook, Admin ↔ Service |
| Windows service | Service Control Manager API (`StartServiceCtrlDispatcher`, `RegisterServiceCtrlHandler`, `SetServiceStatus`, `OpenSCManager`, `CreateService`), NT Event Log (`RegisterEventSource`, `ReportEvent`, message-table `.mc` resource) | Windows NT 4.0 / 2000 | MdmsService, Admin |
| Configuration | **INI files** (`GetPrivateProfileString`/`WritePrivateProfileString`) + **registry** (`HKLM\SOFTWARE\Meridian Supply\Meridian DMS\3.2` install data; `HKCU\Software\Meridian Supply\Meridian DMS` user preferences via `SetRegistryKey`/`GetProfileInt`) | — | All EXEs |
| Printing / reporting | MFC print architecture (`OnPreparePrinting`, `OnBeginPrinting`, `OnPrint`, print preview `CPreviewView`), GDI (`CDC`, `CFont`, `CPen`, `CBrush`), `CPrintDialog`, `CPageSetupDialog`; CSV export | — | Reports, invoices, pick lists |
| E-mail | **Simple MAPI** (`MAPISendMail` via `LoadLibrary("MAPI32.DLL")`) and MFC `ID_FILE_SEND_MAIL` | MAPI 1.0 | Send invoice/statement to customer (graceful if no MAPI client) |
| Online help | **HTML Help 1.3** (`.chm`, `HHCTRL.OCX` loaded dynamically, `HH_HELP_CONTEXT`), MFC `WinHelp` override; project sources `.hhp/.hhc/.hhk/*.htm`; compiled with HTML Help Workshop 1.3 | 1.3 | `help/` |
| Installer | **Inno Setup 2.0** script (`setup\MeridianDMS.iss`) — DLL deployment, `MFC42.DLL`/`MSVCRT.DLL` redistribution notes, MDAC 2.6 prerequisite check, DSN creation, service registration | 2.0.x (2001) | `setup/` |
| Source control (context only) | Microsoft Visual SourceSafe 6.0 (not generated; mentioned in docs as the historical repository; `.scc` files **not** included) | 6.0 | docs only |
| Logging | In-house `CLogger` writing rolling text files + NT Event Log for the service; `TRACE`/`OutputDebugString` in Debug | — | All |
| Testing | In-house console test harness (CppUnit 1.6 existed in 2001 but is not used, to avoid a third-party dependency) | — | MdmsTests |
| Client OS | **Windows 2000 Professional SP2** (primary), Windows NT 4.0 Workstation SP6a (supported), Windows 98 SE (best effort, MBCS) | — | Deployment profile |
| Server OS | **Windows 2000 Server SP2** (SQL Server 2000, file share, scheduler service) | — | Deployment profile |
| Display | 800×600 minimum, 1024×768 recommended, 256 colours+, small fonts (96 DPI) | — | UI rules |

### 3.2 Why this stack is “2001”

- Visual C++ 6.0 (1998) with SP5 (2001) was the dominant C++/MFC toolchain in 2001; Visual Studio .NET 2002 (MFC 7.0) shipped in **February 2002** — so MFC 7+ features are out of period.
- MDAC 2.6 shipped with SQL Server 2000 (2000) and was the 2001 enterprise standard; MDAC 2.7 arrived with Windows XP (October 2001) and may be mentioned as “supported”, not required.
- Windows XP (October 2001) and comctl32 v6 visual styles are **after** the v3.2 design freeze: do not depend on them; note “runs on XP without visual styles”.
- 64-bit Windows did not exist for desktop users in 2001: **Win32 (x86) only**.

### 3.3 VC6 language and library profile (source must compile on VC6 SP5 **and** on the modern compatibility toolset)

**Required idioms (period-authentic):**
- AppWizard/ClassWizard file shapes: `StdAfx.h`/`StdAfx.cpp` precompiled header; include guards `#if !defined(AFX_<NAME>_H__<GUID>__INCLUDED_)` plus `#if _MSC_VER > 1000 #pragma once #endif`; ClassWizard markers `//{{AFX_DATA(CClass)`, `//{{AFX_DATA_MAP`, `//{{AFX_DATA_INIT`, `//{{AFX_MSG(CClass)`, `//{{AFX_MSG_MAP(CClass)`, `//{{AFX_VIRTUAL(CClass)`, `//{{AFX_INSERT_LOCATION}}`, and the closing `//}}AFX_...` comments.
- `#ifdef _DEBUG #define new DEBUG_NEW #undef THIS_FILE static char THIS_FILE[] = __FILE__; #endif` at the top of every `.cpp`.
- MFC types: `CString`, `CStringArray`, `CStringList`, `CArray<T, ARG>`, `CList`, `CMap`, `CTypedPtrArray`, `CTypedPtrList`, `CObArray`, `CPtrArray`, `CTime`, `CTimeSpan`, `COleDateTime`, `COleCurrency` (money!), `COleVariant`, `CFile`, `CStdioFile`, `CArchive`, `CException` hierarchy.
- Hungarian notation (`m_strName`, `m_nQty`, `m_pDoc`, `m_bDirty`, `dwFlags`, `lpszText`, `m_wndToolBar`, `m_ctlList`), `C`-prefixed classes, `I`-prefixed abstract interfaces.
- MFC exceptions by pointer: `THROW(new CMdmsException(...))` / `throw new …`; `TRY { } CATCH(CDBException, e) { … } AND_CATCH(CException, e) { … } END_CATCH` macros in older modules (data layer), C++ `try/catch (CException* e) { …; e->Delete(); }` in newer modules (business layer) — the mix is deliberate and documented.
- `_T()` / `TCHAR` / `LPCTSTR` everywhere; `CString::Format`; `%I64d` for `__int64`.
- Global `theApp`, `AfxGetApp()`, `AfxGetMainWnd()`, singletons (`CMdmsSession::Instance()`, `CLogger::Instance()`).

**Forbidden (did not exist in VC6/MFC 4.2, or breaks VC6):** `CDialogEx`, `CMFC*` classes, `CMDIFrameWndEx`, `CWinAppEx`, `CDockablePane`, `CStringT`, `CAtlString`, `CString::Tokenize` (use `AfxExtractSubString`), `CString::Trim()` (use `TrimLeft()`/`TrimRight()`), `CSimpleArray`, `CImage` (ATL 7), `ON_WM_NCHITTEST`/`ON_WM_ACTIVATEAPP` (signature changed in MFC 7 — avoid), `strsafe.h`, `_s` secure CRT functions (`strcpy_s`, `sprintf_s`), `nullptr`, `auto`, lambdas, range-for, `override`/`final`, `constexpr`, `long long` (use `__int64`), `<cstdint>`, smart pointers, `std::thread`, move semantics, variadic templates, template partial specialisation, member-template tricks, `typename`-heavy STL code, `__declspec(thread)` in DLLs, `#pragma region`.

**VC6 compiler traps the code must avoid:**
- **`for`-scope bug:** VC6 leaks `for (int i…)` into the enclosing scope. Never redeclare the same loop variable in the same function; declare loop counters at the top of the function (`int i;`) — compiles identically on both compilers.
- **Message-map handler syntax:** VC6 ClassWizard emitted unqualified handler names (`ON_COMMAND(ID_X, OnX)`), which modern compilers reject. Always write the qualified form `ON_COMMAND(ID_X, &CClass::OnX)` — accepted by both VC6 and modern MSVC — and keep the ClassWizard comment markers (`//{{AFX_MSG_MAP(CClass)` … `//}}AFX_MSG_MAP`) so the file still looks VC6-generated. The verifier (§18.2) enforces the qualified form.
- `OnTimer` parameter: declare with `UINT_PTR_COMPAT nIDEvent` where `Compat2001.h` defines `typedef UINT UINT_PTR_COMPAT;` for `_MFC_VER < 0x0700` and `UINT_PTR` otherwise. Same for `SetTimer` return and `DWORD_PTR` item data (`SetItemData` → `DWORD_PTR_COMPAT`).
- `ON_MESSAGE` handlers must be `afx_msg LRESULT OnX(WPARAM, LPARAM)` (both compilers).
- No default template arguments in function templates, no `explicit` template instantiation tricks; keep templates trivial (`CTypedPtrArray<CObArray, CProduct*>` is fine).
- Static data members of class templates and in-class initialisation of `static const` integrals: avoid; use `enum { kMaxLines = 999 };`.
- Exceptions thrown across Extension-DLL boundaries are fine (same CRT `/MD`); never mix `/MT` and `/MD`.

### 3.4 MFC class allow-list (MFC 4.2)

Frames/views/docs: `CWinApp`, `CWinThread`, `CFrameWnd`, `CMDIFrameWnd`, `CMDIChildWnd`, `CSplitterWnd`, `CDocTemplate`, `CSingleDocTemplate`, `CMultiDocTemplate`, `CDocument`, `CView`, `CScrollView`, `CFormView`, `CListView`, `CTreeView`, `CEditView`, `CRichEditView` (optional), `CCtrlView`, `CPreviewView` (implicit). Bars: `CToolBar`, `CReBar`, `CStatusBar`, `CDialogBar`, `CControlBar`. Dialogs: `CDialog`, `CPropertySheet`, `CPropertyPage`, `CFileDialog`, `CPrintDialog`, `CPageSetupDialog`, `CColorDialog`, `CFontDialog`, `CFindReplaceDialog`. Controls: `CButton`, `CBitmapButton`, `CEdit`, `CStatic`, `CListBox`, `CCheckListBox`, `CDragListBox`, `CComboBox`, `CComboBoxEx`, `CListCtrl`, `CTreeCtrl`, `CTabCtrl`, `CHeaderCtrl`, `CProgressCtrl`, `CSliderCtrl`, `CSpinButtonCtrl`, `CDateTimeCtrl`, `CMonthCalCtrl`, `CIPAddressCtrl` (Admin), `CAnimateCtrl` (optional), `CRichEditCtrl`, `CToolTipCtrl`, `CImageList`, `CStatusBarCtrl`. GDI: `CDC`, `CPaintDC`, `CClientDC`, `CMemDC`-style own class, `CPen`, `CBrush`, `CFont`, `CBitmap`, `CRgn`. Data: `CDatabase`, `CRecordset`, `CDBException`, `CFieldExchange`, `CLongBinary`. OLE: `COleDataSource`, `COleDataObject`, `COleDropTarget`. Sync: `CCriticalSection`, `CMutex`, `CEvent`, `CSingleLock`. Files: `CFile`, `CStdioFile`, `CMemFile`, `CFileFind`, `CArchive`, `CFileException`, `CArchiveException`.

MFC DAO classes (`CDaoDatabase`, `CDaoRecordset`) existed in 2001 but only support Jet 3.5 in VC6 without a patch — **do not use them**; document this as a period decision in `docs/architecture.md`.

### 3.5 2001 technologies deliberately out of scope

| Period technology | Why excluded | How the spec compensates |
|---|---|---|
| Crystal Reports 8.5 (OCX / RDC) | Commercial licence | Native MFC print/preview reports + CSV export |
| MSFlexGrid / DataGrid ActiveX | Licensing/registration, VB-centric | `CListCtrl` report view with in-place editing (`CListCtrlEx`) |
| COM+ / MTS / DCOM business tier | Complex deployment, not buildable in a sandbox | Business tier is an in-process MFC Extension DLL with service interfaces that *could* be COM-wrapped (noted in the legacy-pattern register) |
| InstallShield 6 / Visual Studio Installer 1.1 | Commercial / obsolete | Inno Setup 2.0-compatible script |
| Visual SourceSafe | Tool, not code | Mentioned only |
| ODBC connection pooling via MTS | Server-side | Simple per-thread connection manager |

### 3.6 Compatibility build profile (modern Visual Studio)

VC6 is rarely installable today. Like the Java 1.4 note in the reference specification, keep the **sources 2001-compatible** and add a *compatibility build profile* that compiles the same files unchanged:

- `compat/vs2022/Meridian.sln` + one `.vcxproj` (+ `.filters`) per VC6 project, generated by `tools/generate_compat_projects.py` from the `.dsp` file lists (single source of truth = `.dsp`).
- Toolset `v143` (or `v142`), **Win32 only**, `UseOfMfc=Dynamic`, `CharacterSet=MultiByte` (requires the VS component *“C++ MFC for latest v143 build tools (x86 & x64)”*; if the MBCS MFC libraries are unavailable, set `Unicode` — the code is `TCHAR`-clean and the verifier checks this), `PrecompiledHeader=Use` with `StdAfx.h`, `/W3`, preprocessor `_CRT_SECURE_NO_WARNINGS;_CRT_NONSTDC_NO_DEPRECATE;_AFX_SECURE_NO_WARNINGS;WINVER=0x0501;_WIN32_WINNT=0x0501` (modern MFC requires ≥ 0x0501 — the only define that differs; set through the `.vcxproj`, while `StdAfx.h` keeps `#ifndef WINVER #define WINVER 0x0500`).
- `LanguageStandard` left at default; `ConformanceMode=false` (permissive), so VC6-style code is accepted.
- Outputs: `compat\vs2022\bin\$(Configuration)\`. Runtime: `mfc140.dll` instead of `MFC42.DLL` — record in the tech-stack report as “compatibility runtime”.
- The compatibility profile is a **build convenience**, not a change of technology. All reports must state both: *“Authored for VC++ 6.0 SP5 / MFC 4.2; verified with <toolset actually used>”*.

### 3.7 Verification levels (report which were achieved)

| Level | Meaning | Required? |
|---|---|---|
| **L0** | Static verifier passes (`python tools\verify_project.py`) | Always |
| **L1a** | Compatibility build: `msbuild compat\vs2022\Meridian.sln /p:Configuration=Release /p:Platform=Win32` → 0 errors (Debug too) | When Windows + VS available; otherwise “not executed” + CI workflow (§14.4) |
| **L1b** | Authentic build: `msdev Meridian.dsw /MAKE "ALL - Win32 Release"` on a VC6 SP5 machine/VM | Optional; report honestly |
| **L2** | `MdmsTests.exe` exits 0 (Jet profile) | When L1 achieved |
| **L3** | Manual UI walkthrough of §18.4 scenarios | When a Windows desktop is available |
| **L4** | SQL Server profile run (SQL Server 2000, or a later SQL Server Express using the same scripts — state which) | Optional |

---

## 4. Architecture and end-to-end technology view

### 4.1 Logical architecture (layers, projects, technologies)

```text
+-----------------------------------------------------------------------------------+
| PRESENTATION  — MeridianDMS.exe (MDI) | MdmsPriceBook.exe (SDI) | MdmsAdmin.exe     |
|  MFC 4.2: CMDIFrameWnd/CMDIChildWnd, CView/CFormView/CListView/CTreeView,          |
|  CSplitterWnd, CDialog, CPropertySheet wizards, CToolBar/CReBar/CStatusBar,         |
|  CDialogBar navigator, COMCTL32 5.81 controls, GDI printing, OLE drag-and-drop      |
|  Message maps (ClassWizard), DDX/DDV, CCmdUI, WM_APP custom messages                |
+-----------------------------------+-----------------------------------------------+
                                    |  C++ calls into exported service classes only
+-----------------------------------v-----------------------------------------------+
| BUSINESS  — MdmsBusiness.dll (MFC Extension DLL, AFX_EXT_CLASS)                    |
|  C*Service classes (CCustomerService, COrderService, CInventoryService, ...)       |
|  Rules: CCreditPolicy, CPricingEngine, CAllocationEngine, CNumbering, CPermission  |
|  Workflows: order lifecycle, PO receiving, invoicing, payment application          |
|  CAuditService, report data builders, EDI parser/validator                          |
+-----------------------------------+-----------------------------------------------+
                                    |  calls DAO classes only
+-----------------------------------v-----------------------------------------------+
| DATA ACCESS — MdmsData.dll (MFC Extension DLL)                                     |
|  CDbConnection (CDatabase wrapper, per-thread), CTransactionScope                  |
|  C*Set : CRecordset (RFX)  |  C*Dao : query/command classes (SQLPrepare/Bind)       |
|  CSqlDialect (Jet vs SQL Server), CAdoHelper (ADO 2.6 #import, bulk paths)         |
+-----------------------------------+-----------------------------------------------+
                                    |  ODBC 3.51 Driver Manager  /  ADO 2.6 (OLE DB)
+-----------------------------------v-----------------------------------------------+
| DATABASE — Microsoft SQL Server 2000 (TCP 1433)   OR   Jet 4.0 .mdb on file share  |
+-----------------------------------------------------------------------------------+
| FOUNDATION — MdmsCommon.dll (MFC Extension DLL): domain entities, value types,      |
|  constants, exceptions, CLogger, CConfig (INI+registry), CCrypto, CCsv, utilities,  |
|  CEventHub. Referenced by every project; references nothing above it.               |
+-----------------------------------------------------------------------------------+
Side processes: MdmsSched.exe (NT service) -> MdmsBusiness/MdmsData (same DLLs)
                MdmsAdmin.exe -> SCM API, ODBCCP32 (SQLConfigDataSource), sqlcmd/osql
Files: EDI drop folder (flat files), .mpb price books, .mqr quote requests, .csv exports
```

### 4.2 Physical / deployment topology (two supported profiles)

```text
PROFILE A — "Enterprise" (SQL Server 2000)
 [Client PCs: Windows 2000 Pro / NT4 SP6a]                 [Server: Windows 2000 Server SP2]
  MeridianDMS.exe + MdmsBusiness/Data/Common.dll   TCP 1433   SQL Server 2000 (database MeridianDMS)
  MFC42.DLL, MSVCRT.DLL, MDAC 2.6, ODBC DSN       -------->   \\SRV\MDMS\ (SMB share)
  local INI + HKCU prefs                                        - EDI\in, EDI\out, EDI\archive
                                                                - Reports\, Exports\ (invoice batches)
                                                              MdmsSched.exe (NT service, LocalSystem / svc account)

PROFILE B — "Standalone / demo" (Jet 4.0)
 [One PC]  MeridianDMS.exe + DLLs + data\MeridianDMS.mdb  (created by MdmsAdmin or first run)
           ODBC DSN "MeridianDMS" -> Microsoft Access Driver (*.mdb) ; no service required
           (optionally shared over SMB for 2–3 users; documented as unsupported for >5 users)
```

Network flows to document in `docs/network-and-firewall-matrix.md`: client → SQL Server TCP 1433 (or Named Pipes 445/139); client → file share (SMB); scheduler → SQL Server 1433; scheduler → EDI folder; client ↔ client none; no inbound ports on clients. Use only reserved example hosts (`MDMS-SQL01.example.test`, `192.0.2.0/24`).

### 4.3 Process and thread view

| Process | Threads | Notes |
|---|---|---|
| `MeridianDMS.exe` | Main UI thread (message pump); **worker threads** via `AfxBeginThread` for report build, EDI preview, stock valuation, CSV export > 2,000 rows; each worker opens **its own** ODBC connection (ODBC connections are not shared across threads) | Workers never touch `CWnd`; they `PostMessage` to an `HWND` |
| `MdmsSched.exe` | SCM control thread, service main thread, one job-runner thread per due job (max 2 concurrent, `CSemaphore`/event) | NT Event Log + log file |
| `MdmsPriceBook.exe` | UI thread only | Reads `.mpb` serialized archives; no DB |
| `MdmsAdmin.exe` | UI thread; one worker thread for schema script execution | |

### 4.4 End-to-end flow example (the agent must implement and document one such trace per module in `docs/catalog/traceability-matrix.md`)

```text
User clicks "Allocate" on Sales Order view
 -> COrderFormView::OnOrderAllocate()                      [ClassWizard message map, ON_COMMAND(ID_ORDER_ALLOCATE)]
 -> COrderService::AllocateOrder(lOrderId, &result)       [MdmsBusiness]  checks permission ORD_ALLOCATE (CPermissionChecker)
 -> CAllocationEngine::Run()                               rules: warehouse priority, bin FIFO, back-order creation
 -> CStockDao::Reserve(), COrderDao::UpdateLineStatus()   [MdmsData]     inside CTransactionScope
 -> CRecordset / SQLExecDirect via ODBC                    [ODBC 3.51 -> SQLSRV32.DLL or ODBCJT32.DLL]
 -> UPDATE STOCK_LEVEL / INSERT ALLOCATION / INSERT AUDIT_LOG  [SQL Server 2000 | Jet 4.0]
 <- COrderService publishes EVT_ORDER_CHANGED, EVT_STOCK_CHANGED via CEventHub
 <- CEventHub::Post()  ->  ::PostMessage(hWnd, WM_MDMS_ORDER_CHANGED, ...) to subscribed views
 <- COrderFormView::OnOrderChanged() refreshes grid; status bar shows "Order SO-010482 allocated (2 lines back-ordered)"
```

### 4.5 Dependency rules (enforced by the static verifier, §18.2)

1. Project dependency direction is strictly: `MdmsClient / MdmsPriceBook / MdmsAdmin / MdmsService / MdmsTests` → `MdmsBusiness` → `MdmsData` → `MdmsCommon`. No upward or sideways references (`MdmsPriceBook` may use `MdmsCommon` only).
2. UI code (`MdmsClient`, `MdmsAdmin`) must not include `afxdb.h`, `sql.h`, `sqlext.h`, DAO/recordset headers, or `#import` ADO. It calls `*Service` classes from `MdmsBusiness` only. (`MdmsAdmin` is allowed `odbcinst.h` for DSN creation and `winsvc.h` — documented exceptions.)
3. `MdmsBusiness` must not include any UI header (`CDialog`, `CView`, `CWnd` derivatives, `AfxMessageBox`, `resource.h` of an EXE). It may use `HWND` + `::PostMessage` only through `CEventHub`.
4. Only `MdmsData` touches `CDatabase`, `CRecordset`, ODBC API or ADO. SQL text lives only in `MdmsData` (and `database/*.sql`).
5. Business services throw `CMdmsException*` subclasses; they never show UI.
6. Entities are plain `CObject`-derived classes in `MdmsCommon`; they carry no behaviour beyond accessors, `Serialize`, `Clone`, `AssertValid`, `Dump`.

### 4.6 Deliberate legacy smells (retain; document each with file/line in `docs/catalog/legacy-pattern-register.md`)

Realistic migration hazards — bounded and intentional; do not add other sloppy code:

1. `COrderEntryDlg` performs a credit-limit pre-check duplicated from `CCreditPolicy` (service remains authoritative).
2. A global `theApp.m_pSession` pointer is dereferenced inside three dialogs.
3. Stored procedures hold some business logic (`sp_AllocateStock`, `sp_AgedReceivables`, `sp_NextNumber`) while the Jet profile re-implements the same logic in C++ — the two must stay behaviourally identical (covered by tests).
4. A **modeless** `CPriceLookupDlg` talks to its owner through `GetParent()->SendMessage()`.
5. List-view column indices are magic numbers shared between `COrderListView` and an export routine.
6. `CDocument::OnOpenDocument` of `CCustomerDoc` performs a database query (document does I/O).
7. Mixed exception styles: `TRY/CATCH` macros in `MdmsData`, C++ `try/catch` in `MdmsBusiness` (§3.3).
8. A `static` mutable cache of tax codes in `CTaxService` with a `CCriticalSection`.
9. Money is `COleCurrency` but quantities are `double` with an epsilon comparison helper (`CQty`), a typical 2001 compromise.
10. UI string literals partly in the string table and partly hard-coded (≈10 %) — makes localisation analysis realistic.

### 4.7 Patterns to implement

| Pattern | Where | Notes |
|---|---|---|
| Document/View | Customer, Product, Order, PO, Invoice documents/views; SDI price book | Docs own `CTypedPtrArray<CObArray, T*>`; `UpdateAllViews` with hint objects |
| Service facade | `MdmsBusiness` `C*Service` classes | Created through `CServiceFactory` (singleton) |
| DAO | `MdmsData` `C*Dao`, `C*Set` | One DAO per aggregate |
| Unit of work | `CTransactionScope` (`CDatabase::BeginTrans/CommitTrans/Rollback`) | RAII-style guard destructor rolls back unless `Commit()` called |
| Strategy | `IPriceRule` (list price, contract price, quantity break, promo) ; `IAllocationPolicy` (FIFO bin, nearest warehouse) | |
| Template method | `CBaseReport::Build()` → `Header/Body/Footer` | |
| Observer | `CEventHub` (Subscribe/Unsubscribe/Post) | Thread-safe with `CCriticalSection` |
| State machine | Order, PO and invoice status transitions in `COrderStateMachine` etc. | Table-driven |
| Factory | `CReportFactory`, `CDbConnectionFactory` | |
| Wizard | `CPropertySheet` with `PSH_WIZARD` | New customer wizard; order-entry wizard for EDI exceptions |

---

## 5. Functional scope — modules and workflows

Implement **14 modules**. Each is a candidate “application module” for later migration mapping; describe each in `docs/module-catalog.md` (id, screens, services, DAOs, tables, workflows, permissions).

| ID | Module | Primary UI | Services | Key tables |
|---|---|---|---|---|
| M01 | Login, session, security | Modal `CDialog`, status bar, idle timer | `CAuthService`, `CPermissionChecker` | APP_USER, APP_ROLE, ROLE_PERMISSION, USER_ROLE, LOGIN_HISTORY |
| M02 | Customers & credit | MDI list + `CFormView` with `CTabCtrl`; wizard | `CCustomerService`, `CCreditPolicy` | CUSTOMER, CUSTOMER_SHIPTO, CUSTOMER_CONTACT, CUSTOMER_GROUP |
| M03 | Suppliers | MDI list + form | `CSupplierService` | SUPPLIER, SUPPLIER_PRODUCT |
| M04 | Product catalogue | `CTreeView` category tree + `CListView` products in `CSplitterWnd`; product form | `CProductService` | PRODUCT_CATEGORY, PRODUCT, UNIT_OF_MEASURE, PRODUCT_UOM |
| M05 | Pricing & discounts | Price-list editor (editable list), rule dialogs | `CPricingService`, `CPricingEngine` | PRICE_LIST, PRICE_LIST_ITEM, DISCOUNT_RULE |
| M06 | Inventory & warehouses | Stock inquiry view, adjustment/transfer dialogs, stock-take wizard | `CInventoryService` | WAREHOUSE, BIN_LOCATION, STOCK_LEVEL, STOCK_MOVEMENT |
| M07 | Sales orders & fulfilment | Order form view (header + line grid), allocation, pick list, shipment, returns | `COrderService`, `CAllocationEngine`, `CFulfilmentService` | SALES_ORDER(_LINE), ALLOCATION, PICK_LIST(_LINE), SHIPMENT(_LINE), RETURN_AUTH(_LINE) |
| M08 | Purchasing & receiving | PO form view, receiving dialog | `CPurchaseService` | PURCHASE_ORDER(_LINE), GOODS_RECEIPT(_LINE) |
| M09 | Invoicing & receivables | Invoice view, payment entry, statements, aging | `CInvoiceService`, `CReceivablesService` | INVOICE(_LINE), PAYMENT, PAYMENT_ALLOCATION, TAX_CODE, FISCAL_PERIOD |
| M10 | Reports | Report parameter dialog, print/preview views | `CReportService` + 10 report classes | read-only |
| M11 | Administration | Dialogs: parameters, warehouses, tax codes, periods, users, roles (tree) | `CAdminService` | SYSTEM_PARAMETER, NUMBER_SEQUENCE, … |
| M12 | Audit trail | List view + filter dialog | `CAuditService` | AUDIT_LOG |
| M13 | Scheduler & EDI (NT service) | `MdmsSched.exe`; EDI review dialog in client; job monitor in Admin tool | `CJobRunner`, `CEdiService`, `CReorderService` | EDI_BATCH, EDI_MESSAGE, JOB_SCHEDULE, JOB_LOG, REORDER_SUGGESTION |
| M14 | Offline price book & quote requests (SDI) + Admin tool | `MdmsPriceBook.exe`, `MdmsAdmin.exe` | `CPriceBookWriter/Reader`, `CSetupService` | (files) + SCHEMA_VERSION |

### 5.1 M01 Login, session, security

- `CLoginDlg` (user name, password, “Remember user name” → HKCU), failed-login counter, lockout after N attempts (parameter, default 5), 15-minute auto-unlock option; `LOGIN_HISTORY` rows; audit events.
- Passwords: random per-user salt + MD5 via CryptoAPI (`CALG_MD5`), stored as hex; documented as period-authentic and weak. “Must change password” flag, `CChangePasswordDlg` with minimum length 6, not equal to previous.
- `CMdmsSession` singleton: user, roles, permissions (`CMapStringToPtr`), warehouse default, login time, last-activity time. Idle logout via `SetTimer` in `CMainFrame` (default 30 min) with 60 s warning.
- Roles: `ORDER_CLERK`, `CUSTOMER_SERVICE`, `WAREHOUSE`, `PURCHASING`, `CREDIT_CONTROL`, `SALES_MANAGER`, `AUDITOR`, `SYSTEM_ADMIN`.
- **Authorization is enforced in the business tier** (`CPermissionChecker::Require("ORD_ALLOCATE")` throws `CSecurityException`) and mirrored in the UI by `ON_UPDATE_COMMAND_UI` (enable/disable) and by hiding navigator-tree nodes.
- Permission codes (constants in `MdmsConstants.h`): `CUST_VIEW, CUST_EDIT, CUST_CREDIT, SUPP_VIEW, SUPP_EDIT, PROD_VIEW, PROD_EDIT, PRICE_EDIT, STOCK_VIEW, STOCK_ADJUST, STOCK_TRANSFER, ORD_VIEW, ORD_EDIT, ORD_ALLOCATE, ORD_SHIP, ORD_RETURN, PO_VIEW, PO_EDIT, PO_APPROVE, PO_RECEIVE, INV_VIEW, INV_POST, PAY_ENTER, PAY_REVERSE, RPT_VIEW, RPT_EXPORT, ADMIN_REF, ADMIN_USER, AUDIT_VIEW, EDI_REVIEW, JOB_ADMIN`.

### 5.2 M02 Customers & credit

- `CCustomerListView : CListView` (report mode, sortable columns, `LVN_COLUMNCLICK`, `NM_DBLCLK` opens detail, `LVN_ITEMCHANGED` updates toolbar/status, `NM_CUSTOMDRAW` colours on-hold customers red, context menu).
- Quick-search bar (`CDialogBar` in the child frame or in the form view top): customer code, name (prefix match), group, status, salesperson, credit-hold flag.
- `CCustomerFormView : CFormView` with `CTabCtrl` pages: General | Addresses (ship-to list) | Contacts | Credit & terms | Open orders | Open invoices | Notes. Child lists are `CListCtrl`s on the form.
- Add/Edit (`CCustomerEditDlg`), Ship-to edit (`CShipToDlg`), Contact edit (`CContactDlg`), put on hold / release hold with reason (`CReasonDlg`), merge duplicate (service-level), delete only if no transactions (hard delete with confirmation) — exercising **Delete**.
- New-customer wizard `CNewCustomerSheet : CPropertySheet` (PSH_WIZARD): pages `CWizCompanyPage`, `CWizAddressPage`, `CWizTermsPage`, `CWizSummaryPage`.
- Fields: customer ID, code (`C00001`), name, trade name, group, status (`ACTIVE|ON_HOLD|INACTIVE`), tax-exempt flag + certificate no., bill-to address (2 lines, city, state/region, postal, country), phone, fax, e-mail, website, salesperson, price list, payment terms (`NET30`, `NET15`, `2/10 NET30`, `COD`), credit limit (COleCurrency), credit-hold flag, currency (USD only), created/updated stamps + user.
- Credit rule (`CCreditPolicy`): exposure = open invoices + unbilled shipped orders + open orders at 100 % → order confirm blocked when exposure + order total > credit limit unless `CUST_CREDIT` override with reason (audited).
- Validation (single authority `CCustomerValidator` in MdmsBusiness): required fields, code format, e-mail (one `@` and a dot after it), phone digits, postal code per country (US 5/9 digits, CA `A1A 1A1`), credit limit ≥ 0, ≤ parameter max.

### 5.3 M03 Suppliers

Supplier list/form (`CSupplierListView`, `CSupplierFormView`), lead time days, minimum order value, payment terms, preferred flag, supplier-product cross-reference grid (supplier SKU, cost, lead time, MOQ, preferred). Add/edit/deactivate/delete (delete blocked when POs exist).

### 5.4 M04 Product catalogue

- Main screen `CCatalogFrame` (MDI child) with `CSplitterWnd` (static 2 panes): left `CCategoryTreeView : CTreeView` (3-level hierarchy, image list, drag a product onto a category to re-parent using **OLE drag-and-drop** `COleDataSource`/`COleDropTarget`), right `CProductListView : CListView`.
- `CProductFormView` with tabs: General | Units of measure | Pricing | Stock by warehouse | Suppliers | Movement history.
- Product fields: SKU (`MSC-10001`), description (60), long description, category, status (`ACTIVE|DISCONTINUED|PHASE_OUT`), base UoM, sales UoM conversions (e.g. BOX = 12 EA), weight, dimensions, barcode (EAN-13 check-digit rule), standard cost, last cost, list price, tax code, reorder point, reorder qty, preferred supplier, serial/lot tracked flag (`NONE|LOT`), image path (bitmap displayed with `CBitmap`/`LoadImage`).
- Rules: SKU unique; cannot delete product with movements (discontinue instead); UoM conversions positive; barcode check-digit validated.

### 5.5 M05 Pricing & discounts

`CPricingEngine::Price(customer, product, qty, date, uom)` resolves, in order: customer contract price → promotional price (date-bounded) → customer price list → default list price; then quantity-break discount rule, then customer-group percentage discount; rounds to 2 dp (banker’s rounding on `COleCurrency` via helper); returns price + explanation string used by the order line “Why this price?” dialog (`CPriceExplainDlg`). Price-list editor (`CPriceListView` with in-place cell editing through `CListCtrlEx`), copy price list with % uplift (progress dialog + worker thread), effective-date ranges, import/export CSV.

### 5.6 M06 Inventory & warehouses

- Warehouses (4) with bins (`AISLE-RACK-SHELF`). Stock level per product / warehouse / bin: on-hand, allocated, on-order, in-transit, available = on-hand − allocated.
- `CStockInquiryView` (list + filter bar: SKU/description, warehouse, category, below-reorder, zero-stock). Movement history dialog.
- Operations (each a dialog + service call + `STOCK_MOVEMENT` rows + audit): stock adjustment with reason codes (`CADJ_COUNT, DAMAGE, FOUND, EXPIRED`), inter-warehouse transfer (two-step: ship → receive, with `IN_TRANSIT`), bin relocation, **stock-take wizard** (`CStockTakeSheet`: select scope → enter counts in an editable list → review variances → post adjustments).
- Valuation: weighted-average cost recalculated on receipt (`CCostingService`), stock valuation report.

### 5.7 M07 Sales orders & fulfilment (largest module)

- Order lifecycle states: `QUOTE → OPEN → CONFIRMED → ALLOCATED(partial/full) → PICKED → SHIPPED(partial/full) → INVOICED → CLOSED`, plus `CANCELLED`, `ON_CREDIT_HOLD`.
- `COrderListView` (filters: order no., customer, status, date range, salesperson, warehouse); `COrderFormView` (header: customer picker, bill-to/ship-to combos, order/required dates, PO ref, terms, salesperson, warehouse; line grid `CListCtrl` with in-place edit for qty/price/discount; totals panel; notes `CEdit`). Add line via `CProductPickerDlg` (modal, returns selection through public members — legacy smell) or direct SKU entry with barcode-scan style Enter handling.
- Operations: Save, Confirm (credit check + pricing refresh + stock availability warning), Allocate (engine, §4.4), Release back-orders (scheduler also does it), Print pick list (`CPickListView` print), Ship (`CShipmentDlg`: per-line shipped qty, carrier, tracking no.), Create invoice, Cancel (with reason; releases allocation), Duplicate order, Convert quote → order.
- Returns: `CReturnAuthDlg` (RMA against a shipped line, reason, restock flag) → credit note via `CInvoiceService`.
- Rules (examples): qty > 0; line qty ≤ 99,999; price override needs `ORD_EDIT` + reason when below cost; cannot edit confirmed lines except add notes unless unconfirmed; customer on hold blocks confirm; allocation never exceeds available; ship qty ≤ allocated; partial shipments allowed per customer flag; order number `SO-000001` from `NUMBER_SEQUENCE`; tax calculated per line by tax code unless customer tax-exempt.
- Order entry wizard for EDI exceptions: `COrderFromEdiSheet` fixes unmatched SKUs/ship-tos and creates the order.

### 5.8 M08 Purchasing & receiving

PO lifecycle `DRAFT → APPROVED → SENT → PARTIALLY_RECEIVED → RECEIVED → CLOSED / CANCELLED`. `CPurchaseOrderFormView` (header + lines), approval by `PO_APPROVE` when total > threshold parameter; `CReceivingDlg` (receive per line into a warehouse/bin, over-receipt tolerance %, creates `GOODS_RECEIPT`, `STOCK_MOVEMENT`, updates costing and on-order); create PO from reorder suggestions (M13) via multi-select; print PO; e-mail PO via MAPI.

### 5.9 M09 Invoicing & receivables

- Invoice created from shipped lines (one or several shipments), `INV-000001`, due date from terms, tax breakdown, posting to a `FISCAL_PERIOD` (closed periods reject posting). Credit notes for returns. `CInvoiceFormView` (read-mostly) with print (`OnPrint` layout: logo bitmap, address blocks, line table, totals, remittance stub) and **send by e-mail** (MAPI).
- `CPaymentDlg`: customer, amount, method (`CHEQUE|EFT|CARD|CASH`), reference, date; **allocation grid** (auto-allocate oldest-first or manual) → `PAYMENT_ALLOCATION`; over-payment kept as unapplied credit; reversal (`PAY_REVERSE`) with reason.
- Statements per customer (date range), **aged receivables** (current, 1–30, 31–60, 61–90, 90+), customer account inquiry (`CCustomerAccountView`), dunning list (overdue > N days → letter text file via `CLetterWriter`).
- Export invoice batch to the fictional accounting system (`CAccountingExporter`, fixed-width flat file `INVyyyymmdd.dat`, control totals), marks invoices exported.

### 5.10 M10 Reports (10 reports; print preview + CSV; title, parameters summary, generated timestamp, “no data” state)

1 Customer list; 2 Sales by customer/period; 3 Sales by product/category; 4 Open orders & back-orders; 5 Stock valuation; 6 Stock below reorder point; 7 Aged receivables; 8 Customer statement; 9 Open purchase orders; 10 Audit/user activity.
`CReportView : CScrollView` base (`OnPrepareDC`, `OnDraw`, `OnPreparePrinting`, `OnBeginPrinting`, `OnPrint`, `OnEndPrinting`, multi-page pagination, header/footer, fonts via `CFont::CreatePointFont`), `CReportDoc` holds a `CReportTable`. A simple bar chart (sales by month) is drawn with GDI in report 2. Reports run on a worker thread with a modeless `CProgressDlg` for large ranges.

### 5.11 M11 Administration

Tabs/dialogs for: system parameters (tree grouped by category, typed editors), warehouses and bins, tax codes, payment terms, fiscal periods (open/close with checks), number sequences, reason codes, units of measure, users (list + edit + reset password + unlock), roles & permissions (`CTreeCtrl` with check boxes simulated by state images — `TVS_CHECKBOXES` is IE 4.7+, available; use state-image approach for reliability), preferences (`COptionsSheet`: General, Display, Printing, Paths). Every change audited with before/after values. Last active `SYSTEM_ADMIN` cannot be removed.

### 5.12 M12 Audit trail

`CAuditListView` + `CAuditFilterDlg` (user, event type, entity, date range, outcome), detail pane, CSV export. Audit fields: ID, timestamp, user, workstation (`GetComputerName`), event type, entity type, entity key, description, before/after text, outcome (`SUCCESS|FAILURE|DENIED`), correlation id. **Never log passwords or hashes.**

### 5.13 M13 Scheduler service & EDI (`MdmsSched.exe`)

- NT service skeleton per §8.1. Jobs (table-driven from `JOB_SCHEDULE`; interval or daily time): **EDI inbound poll** (every 5 min), **back-order allocation** (hourly), **re-order suggestions** (nightly), **stock snapshot** (nightly), **invoice export** (nightly), **housekeeping** (log purge, archive EDI files, audit retention). Each run writes `JOB_LOG` rows, NT Event Log entries and the text log.
- **EDI**: fixed-width / delimited purchase-order files from customers (`850`-like layout described in `docs/edi-file-format.md`: header record `H`, line records `L`, trailer `T` with control totals) placed in `EDI\in`. `CEdiService` parses with `CStdioFile`, validates (customer, SKU cross-reference, qty, ship-to), creates `SALES_ORDER` rows (status `OPEN`) for valid messages and `EDI_MESSAGE` exceptions for invalid ones; file moved to `EDI\archive` or `EDI\error`. Bulk inserts use **ADO 2.6** (`CAdoHelper::BulkInsert`) — the only place ADO is used for writes.
- Client side: `CEdiReviewView` lists batches/messages/exceptions, with “Fix and create order” (wizard) and “Reject”.
- Re-order suggestions: for each product below reorder point (available + on-order < reorder point) create `REORDER_SUGGESTION` with supplier, qty (reorder qty rounded to supplier MOQ), estimated cost; purchasing converts to POs (M08).

### 5.14 M14 Offline price book (SDI) & Admin tool

- **`MdmsPriceBook.exe` (SDI):** opens `.mpb` files (price book export from client: `CPriceBookWriter` uses `CArchive` with schema version + `DECLARE_SERIAL` entities), shows products/prices in a `CListView` with filter edit box, category combo and “Quote basket” pane; builds a quote request (`.mqr`, text format §A.7) that the client imports (`File → Import quote request`), prints price lists via MFC print preview, registers `.mpb`/`.mqr` extensions (`RegisterShellFileTypes`, `EnableShellOpen`), MRU list, and receives file paths from the main client via `WM_COPYDATA`.
- **`MdmsAdmin.exe` (dialog-based):** tabs — *Database* (choose profile; create Jet `.mdb` using `SQLConfigDataSource(ODBC_ADD_DSN, "Microsoft Access Driver (*.mdb)", "CREATE_DB=…")`; create System DSN for SQL Server; test connection; run schema/seed scripts with progress; schema version display), *Service* (install/remove/start/stop/query `MdmsSched` through SCM API), *Jobs* (view JOB_LOG, trigger a job), *Diagnostics* (versions of MFC42/MSVCRT/COMCTL32/MDAC/ODBC drivers via `GetFileVersionInfo`, registry install keys, log tail).

---

## 6. Data model

### 6.1 Required tables (minimum 45)

| Group | Tables |
|---|---|
| Reference | `WAREHOUSE`, `BIN_LOCATION`, `UNIT_OF_MEASURE`, `TAX_CODE`, `PAYMENT_TERMS`, `REASON_CODE`, `FISCAL_PERIOD`, `NUMBER_SEQUENCE`, `SYSTEM_PARAMETER`, `SCHEMA_VERSION` |
| Customers | `CUSTOMER_GROUP`, `CUSTOMER`, `CUSTOMER_SHIPTO`, `CUSTOMER_CONTACT` |
| Suppliers | `SUPPLIER`, `SUPPLIER_PRODUCT` |
| Catalogue & pricing | `PRODUCT_CATEGORY`, `PRODUCT`, `PRODUCT_UOM`, `PRICE_LIST`, `PRICE_LIST_ITEM`, `DISCOUNT_RULE` |
| Inventory | `STOCK_LEVEL`, `STOCK_MOVEMENT`, `STOCK_TAKE`, `STOCK_TAKE_LINE` |
| Sales | `SALES_ORDER`, `SALES_ORDER_LINE`, `ALLOCATION`, `PICK_LIST`, `PICK_LIST_LINE`, `SHIPMENT`, `SHIPMENT_LINE`, `RETURN_AUTH`, `RETURN_AUTH_LINE` |
| Purchasing | `PURCHASE_ORDER`, `PURCHASE_ORDER_LINE`, `GOODS_RECEIPT`, `GOODS_RECEIPT_LINE` |
| Receivables | `INVOICE`, `INVOICE_LINE`, `PAYMENT`, `PAYMENT_ALLOCATION` |
| Security & audit | `APP_USER`, `APP_ROLE`, `ROLE_PERMISSION`, `USER_ROLE`, `LOGIN_HISTORY`, `AUDIT_LOG` |
| Integration & jobs | `EDI_BATCH`, `EDI_MESSAGE`, `JOB_SCHEDULE`, `JOB_LOG`, `REORDER_SUGGESTION` |

### 6.2 Design requirements

- Surrogate integer primary keys (`IDENTITY(1,1)` on SQL Server, `COUNTER`/`AUTOINCREMENT` on Jet) and business keys with unique indexes; **foreign keys for every relationship**; `CHECK` constraints for status domains (SQL Server; Jet 4.0 supports CHECK via ADO/`ALTER TABLE` — if the ODBC driver rejects it, document and enforce in C++).
- Money columns `MONEY`/`DECIMAL(19,4)` (SQL Server) and `CURRENCY` (Jet); quantities `DECIMAL(12,3)`/`DOUBLE`; rates `DECIMAL(9,6)`; dates `DATETIME`; booleans `BIT`/`YESNO`; text `VARCHAR(n)`/`TEXT(n)` — ANSI (no `NVARCHAR`; matches MBCS build).
- Audit columns on master/transaction tables: `CreatedAt`, `CreatedBy`, `UpdatedAt`, `UpdatedBy`; **optimistic concurrency** through an `UpdatedAt` stamp compared in `UPDATE … WHERE Id=? AND UpdatedAt=?`; a zero-row result raises `CConcurrencyException` and the UI offers “Reload / Overwrite”.
- Indexes for search paths (customer code/name, product SKU/description, order number/customer/status/date, stock by product+warehouse, movement by product+date, invoice by customer+due date, audit by date).
- **SQL Server 2000 specifics:** ~8 stored procedures (`sp_NextNumber`, `sp_AllocateStock`, `sp_StockValuation`, `sp_AgedReceivables`, `sp_SalesByPeriod`, `sp_ReorderSuggestions`, `sp_PostStockMovement`, `sp_PurgeAudit`), 4 triggers (audit stamp on selected tables; `trg_StockLevel_NonNegative`; `trg_Invoice_PeriodOpen`; `trg_Product_NoDeleteWithMovements`), 3 views (`vw_OpenOrders`, `vw_CustomerBalance`, `vw_StockAvailability`), one scheduled-job script (SQL Agent) as documentation only.
- **Jet 4.0 specifics:** no stored procedures/triggers; equivalent logic implemented in `MdmsBusiness`/`MdmsData` (`CSqlDialect` + `CNumberSequenceDao`); views as stored queries via DDL `CREATE VIEW`; `TOP n` vs `LIMIT` handled by dialect; `#` date literals vs `'…'` handled by dialect; `LIKE` wildcards `*`/`%` handled by dialect.
- Record all dialect differences in `database/README.md` and `docs/data-dictionary.md` (table, column, type per profile, PK/FK, description) plus an ER diagram (ASCII or Mermaid).
- **Seed data (minimum, deterministic via `tools/generate_seed_data.py` with fixed random seed):** 4 warehouses / 40 bins, 12 users across all roles, 150 customers (≈ 220 ship-tos, ≈ 300 contacts), 25 suppliers, 3-level category tree with 40 categories, 600 products (with UoMs), 5 price lists / 3,000 price items / 30 discount rules, stock levels for all products in ≥ 2 warehouses, 400 sales orders (≈ 1,400 lines, all statuses), 60 purchase orders, 300 invoices, 200 payments with allocations, 12 fiscal periods, 20 EDI messages (5 invalid), 6 job schedules, 100 audit rows, 20 system parameters. Fictional names; `example.com`; phone `555-01xx`.

### 6.3 SQL deliverables

```text
database/
  sqlserver/schema.sql  indexes.sql  procedures.sql  triggers.sql  views.sql  seed-data.sql  drop-schema.sql  reset-and-reseed.sql
  jet/schema.sql        indexes.sql  views.sql        seed-data.sql  drop-schema.sql
  seed/*.csv            (single source for both profiles; loaded by MdmsAdmin or osql scripts)
  README.md             (setup for both profiles, differences, ODBC DSN settings)
```

DSN-less alternatives are documented but the app uses the **System DSN `MeridianDMS`** (period practice): `DSN=MeridianDMS;UID=mdms_app;PWD=<placeholder>;APP=Meridian DMS;WSID=<computer>`. Never commit a real password; the INI contains `PWD=` placeholder and the registry/Admin tool stores the local test password (clearly fake).

---

## 7. Domain model and class design

### 7.1 Class families

| Family | Project | Classes (minimum) |
|---|---|---|
| Value types | MdmsCommon | `CQty` (double + epsilon, 3 dp), `CMoneyUtil` (COleCurrency helpers: round, format, parse, percent), `CDateUtil`, `CPageRequest`, `CKey` helpers; `CBarcode` (EAN-13 check digit), `CDocNumber` |
| Entities (`CObject`, `DECLARE_SERIAL`, `Serialize`, `Clone`, `AssertValid`, `Dump`) | MdmsCommon | `CCustomer`, `CShipTo`, `CContact`, `CSupplier`, `CProduct`, `CProductCategory`, `CProductUom`, `CPriceList`, `CPriceItem`, `CDiscountRule`, `CWarehouse`, `CBin`, `CStockLevel`, `CStockMovement`, `CSalesOrder`, `COrderLine`, `CAllocation`, `CPickList`, `CShipment`, `CReturnAuth`, `CPurchaseOrder`, `CPoLine`, `CGoodsReceipt`, `CInvoice`, `CInvoiceLine`, `CPayment`, `CPaymentAlloc`, `CTaxCode`, `CFiscalPeriod`, `CAppUser`, `CAppRole`, `CAuditEvent`, `CEdiBatch`, `CEdiMessage`, `CJobSchedule`, `CJobLog`, `CReorderSuggestion`, `CSystemParam` |
| Criteria | MdmsCommon | `CCustomerCriteria`, `CProductCriteria`, `COrderCriteria`, `CStockCriteria`, `CInvoiceCriteria`, `CAuditCriteria`, … (`Reset()`, `ToString()` for logging) |
| Constants/messages | MdmsCommon | `MdmsConstants.h` (permissions, statuses, event ids, limits), `MdmsMessages.h` (`WM_MDMS_*`), `MdmsErrors.h` (`EMdmsError` codes) |
| Exceptions | MdmsCommon | `CMdmsException : CException` → `CValidationException`, `CBusinessRuleException`, `CSecurityException`, `CDataAccessException`, `CNotFoundException`, `CConcurrencyException`, `CConfigException`; each carries code, message, optional field name; `GetErrorMessage` overridden |
| Infrastructure | MdmsCommon | `CLogger`, `CConfig`, `CIniFile`, `CRegistryHelper`, `CCrypto`, `CCsvWriter`, `CCsvReader`, `CFileUtil`, `CStringUtil`, `CEventHub`, `CVersionInfo` |
| Data access | MdmsData | `CDbConnection`, `CDbConnectionFactory`, `CTransactionScope`, `CSqlDialect`, `CSqlBuilder`, `CSqlCommand` (prepared/bound raw ODBC), `CAdoHelper`; recordsets `CCustomerSet`, `CProductSet`, `CStockLevelSet`, `COrderHeaderSet`, `COrderLineSet`, `CInvoiceSet`, `CAuditSet`, `CParameterSet` (RFX); DAOs `CCustomerDao`, `CSupplierDao`, `CProductDao`, `CPricingDao`, `CStockDao`, `COrderDao`, `CFulfilmentDao`, `CPurchaseDao`, `CInvoiceDao`, `CPaymentDao`, `CUserDao`, `CAuditDao`, `CAdminDao`, `CEdiDao`, `CJobDao`, `CNumberSequenceDao` |
| Business | MdmsBusiness | services listed in §5 + `CServiceFactory`, `CPermissionChecker`, `CCreditPolicy`, `CPricingEngine`, `CAllocationEngine`, `CCostingService`, `COrderStateMachine`, `CPoStateMachine`, `CNumbering`, `CCustomerValidator`, `CProductValidator`, `COrderValidator`, `CServiceTimer` |
| Reports | MdmsBusiness | `CReportTable`, `CBaseReport` + 10 reports, `CReportFactory`, `CPriceBookWriter/Reader`, `CQuoteRequestReader`, `CAccountingExporter`, `CLetterWriter` |
| Service/IPC | MdmsService | `CServiceBase` (SCM glue), `CJobRunner`, job classes |

### 7.2 OOP expectations

- Encapsulation (private data + accessors; public data only in documented smells); inheritance and polymorphism (`CTxnBaseDlg`, `CBaseReport`, `IPriceRule`/`IAllocationPolicy` abstract classes, `CBaseListView : CListView`, `CBaseFormView : CFormView`, `CBaseEditDlg : CDialog`); composition (documents own result arrays; views hold non-owning document pointers; services own DAOs created on demand).
- **Reusable UI components** (`MdmsClient\UI\Common`): `CBaseListView`, `CBaseFormView`, `CBaseEditDlg`, `CListCtrlEx` (in-place edit, sorting, custom draw, column persistence), `CCurrencyEdit`, `CQtyEdit`, `CDateEdit`, `CPickerDlg` base, `CResizeHelper` (anchored resizing for sizable dialogs; VC6 has no built-in), `CErrorPresenter`, `CWaitHelper`, `CCsvExportHelper`, `CPrintHelper`, `CStatusBarHelper`, `COwnerDrawButton` (`CButton` with `BS_OWNERDRAW`).
- **Memory management policy** (`docs/memory-ownership.md`): every `new` has a documented owner (`delete` in destructor, `DeleteContents`, `PostNcDestroy`); helper `FreePtrArray(CTypedPtrArray<…>&)`; DAOs return newly allocated entities (caller deletes) and fill caller-supplied arrays (caller owns elements); `DEBUG_NEW` in every `.cpp`; `ASSERT/VERIFY/TRACE`, `AssertValid`, `Dump`, `CMemoryState` leak checkpoints in the test harness and at app exit.
- Naming: files `<ClassName>.h/.cpp` (VC6 AppWizard style, 8.3 not required); classes `CXxx`, interfaces `IXxx`; members `m_`; statics `s_`; globals `g_`; resource IDs `IDD_<SCREEN>`, `IDC_<SCREEN>_<CONTROL>`, `ID_<MENU>_<ACTION>`, `IDS_<TEXT>`, `IDR_<WINDOW>`, `IDB_/IDI_/IDM_`; DLL export macro per project: `MDMSCOMMON_API`, `MDMSDATA_API`, `MDMSBUSINESS_API` mapped to `AFX_EXT_CLASS` (`_AFXEXT` defined in each DLL project).
- **Extension-DLL boilerplate (mandatory, authentic):** `static AFX_EXTENSION_MODULE XxxDLL = { NULL, NULL };` + `DllMain` calling `AfxInitExtensionModule` / `new CDynLinkLibrary(XxxDLL)` / `AfxTermExtensionModule`; `Init<Xxx>()` export called by the EXE so the DLL’s resources join the resource chain; a small `.def` exports `Mdms<Name>GetVersion`.

---

## 8. Windows-specific integrations (2001 Win32 API usage)

### 8.1 NT service skeleton (`MdmsSched.exe`, module M13)

Authentic Win32 service, with MFC used only as a library (`AfxWinInit` in `main`, no `CWinApp::Run`):

```text
int main(int argc, char* argv[])
  1. AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0)   // MFC core for CString/CDatabase
  2. switch on argv[1]: "/install" -> CServiceControl::Install(); "/remove" -> Remove(); "/console" -> run job loop in foreground (debug); no switch -> service mode
  3. SERVICE_TABLE_ENTRY table[] = { { "MdmsSched", ServiceMain }, { NULL, NULL } };  StartServiceCtrlDispatcher(table);
void WINAPI ServiceMain(DWORD, LPTSTR*)
  - RegisterServiceCtrlHandler("MdmsSched", Handler); report SERVICE_START_PENDING (SetServiceStatus with wait hint, checkpoint++)
  - load CConfig, open DB connection, start CJobRunner thread (AfxBeginThread), report SERVICE_RUNNING
  - wait on m_hStopEvent (CEvent); report SERVICE_STOP_PENDING -> SERVICE_STOPPED
void WINAPI Handler(DWORD ctrl)   // SERVICE_CONTROL_STOP / SHUTDOWN / PAUSE / CONTINUE / INTERROGATE
```

Install uses `OpenSCManager` + `CreateService(SERVICE_WIN32_OWN_PROCESS, SERVICE_AUTO_START)` and sets the description through `ChangeServiceConfig2` only if available (Windows 2000+; load dynamically). Events are written to the NT Event Log through `RegisterEventSource`/`ReportEvent` with message IDs from `MdmsEvents.mc` (compiled by `mc.exe` → `.rc` + `.h` + `.bin`, a genuine 2001 build step wired into the `.dsp` as a custom build). The Admin tool controls the service (start/stop/status) with `OpenService`/`StartService`/`ControlService`/`QueryServiceStatus`.

### 8.2 Required Win32 / system API usage (each must appear in real code)

| Area | APIs | Where |
|---|---|---|
| Registry | `SetRegistryKey`, `GetProfileInt/String`, `WriteProfile*`, `RegOpenKeyEx/RegQueryValueEx/RegSetValueEx` in `CRegistryHelper` (install path, DB profile, last user, window placement, MRU) | all EXEs |
| INI | `GetPrivateProfileString/Int/Section`, `WritePrivateProfileString` | `CConfig` |
| Single instance | `CreateMutex("MeridianDMS.SingleInstance")`, `FindWindow`, `SetForegroundWindow`, `ShowWindow(SW_RESTORE)` | Client, PriceBook |
| Cross-process | `WM_COPYDATA` + `COPYDATASTRUCT` (client → price book: open `.mpb`; price book → client: import `.mqr`), `RegisterWindowMessage("MeridianDMS.Broadcast")`, `CreateProcess`, `WaitForSingleObject` | Client, PriceBook, Admin |
| Shell | `ShellExecute` (open exports, help, e-mail client), `SHGetSpecialFolderPath(CSIDL_PERSONAL / CSIDL_APPDATA)`, `SHBrowseForFolder` (EDI folder pick), `DragAcceptFiles` / `OnDropFiles` (drop `.mpb`/`.csv`), `RegisterShellFileTypes` + `EnableShellOpen` (`.mpb`, `.mqr`) | Client, PriceBook, Admin |
| Clipboard / OLE | `COleDataSource` (copy grid rows as text/CSV), `COleDropTarget` (drag product onto category), `OpenClipboard/SetClipboardData` for receipts | Client |
| System info | `GetComputerName`, `GetUserName`, `GetVersionEx`, `GetDiskFreeSpace`, `GlobalMemoryStatus` | About, Admin, audit |
| Files | `CFile`, `CStdioFile`, `CFileFind`, `CreateDirectory`, `MoveFile`, `CopyFile`, `GetTempPath/GetTempFileName`, `GetFileAttributes`, file locking for EDI pickup (open exclusive, skip if busy) | EDI, exports, backup |
| Security | CryptoAPI MD5 (`CryptAcquireContext(PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)`, `CryptCreateHash`, `CryptHashData`, `CryptGetHashParam`) | `CCrypto` |
| ODBC admin | `SQLConfigDataSource`, `SQLGetInstalledDrivers`, `SQLInstallerError` (`ODBCCP32.LIB`) | Admin |
| Printing | `CPrintDialog`, `CPageSetupDialog`, `AfxGetApp()->GetPrinterDeviceDefaults`, `CDC::StartDoc/StartPage/EndPage/EndDoc` (pick list direct print) | Reports |
| Mail | `MAPISendMail` via dynamic `LoadLibrary("MAPI32.DLL")`/`GetProcAddress` | Invoice/statement e-mail |
| Help | `HtmlHelp` via dynamic load of `HHCTRL.OCX`, fallback `ShellExecute` of `docs\user-guide.htm` | F1, Help menu |
| Diagnostics | `OutputDebugString`, `TRACE`, `CMemoryState`, `_CrtSetDbgFlag` | Debug builds |
| Timers/idle | `SetTimer`, `OnIdle` override (refresh toolbar state, flush audit buffer) | Client |

---

## 9. User interface requirements (MDI client and companions)

### 9.1 Main frame (`MeridianDMS.exe`)

- `CMainFrame : CMDIFrameWnd` with: menu bar; `CToolBar` (standard) + second `CToolBar` (module shortcuts) hosted in a `CReBar` (IE 4+ rebar — authentic for 2001); `CStatusBar` panes (message | user | role | warehouse | DB profile | caps/num | clock); a left **navigator** implemented as a `CDialogBar`-hosted `CTreeCtrl` (module → screen nodes with `CImageList`; double-click/Enter opens screen; hidden nodes for missing permissions). Splitter between navigator and MDI client is *not* used (classic fixed-width docking via `CControlBar` `EnableDocking`).
- Menus: **File** (New Customer Wizard, Open Price-Book File, Print Setup, Send Mail, MRU, Exit), **Customers**, **Sales** (Quotes/Orders, Allocation, Pick Lists, Shipments, Returns, EDI Review), **Purchasing**, **Inventory** (Stock Inquiry, Adjustment, Transfer, Stock-take), **Catalogue** (Products, Categories, Price Lists, Discounts), **Receivables** (Invoices, Payments, Statements, Aging), **Reports**, **Administration** (Parameters, Warehouses, Tax, Terms, Periods, Users, Roles, Sequences, Backup), **Audit**, **Window** (New, Cascade, Tile H/V, Arrange Icons, list), **Help** (Contents, Search, About).
- Accelerators (Ctrl+N, Ctrl+F find, F5 refresh, Ctrl+P print, F2 edit, Del, Ctrl+Tab next window, F1 help…); tooltips and status-bar prompts for every command via string-table entries (`prompt\ntooltip`).
- Toolbar bitmaps 16×15 (256-colour `.bmp`, standard `IDR_MAINFRAME` toolbar strip; created by `tools/generate_assets.py` using a pure-Python BMP writer with distinct glyphs) and `.ico` files (32×32 and 16×16, 256-colour). No PNG/alpha assets (not period).
- Window placement, toolbar/docking state (`SaveBarState/LoadBarState`), MRU and last user stored in `HKCU\Software\Meridian Supply\Meridian DMS`.

### 9.2 Required screens (minimum **60** UI surfaces)

Count every dialog template, form view, list/tree/scroll view, wizard page and bar. Provide this table, generated, in `docs/catalog/screen-catalog.md`.

| # | Screen | MFC class | Kind |
|---|---|---|---|
| 1 | Login | `CLoginDlg` | `CDialog` modal |
| 2 | Main frame, rebar, status bar, navigator bar | `CMainFrame`, `CNavigatorBar` | frame / `CDialogBar` |
| 3 | Operations dashboard (KPIs, open orders, low stock, overdue invoices) | `CHomeView : CFormView` | MDI form view |
| 4–6 | Customer list, detail (tabs), edit | `CCustomerListView`, `CCustomerFormView`, `CCustomerEditDlg` | list / form / dialog |
| 7–8 | Ship-to edit, contact edit | `CShipToDlg`, `CContactDlg` | dialogs |
| 9–12 | New-customer wizard (4 pages) | `CNewCustomerSheet`, `CWiz*Page` | wizard |
| 13 | Customer picker | `CCustomerPickerDlg` | dialog |
| 14 | Reason prompt | `CReasonDlg` | dialog |
| 15–16 | Supplier list, form | `CSupplierListView`, `CSupplierFormView` | list / form |
| 17 | Catalogue frame (tree + list splitter) | `CCatalogFrame`, `CCategoryTreeView`, `CProductListView` | splitter frame |
| 18 | Product form (tabs) | `CProductFormView` | form |
| 19 | Product edit, UoM edit | `CProductEditDlg`, `CUomDlg` | dialogs |
| 20 | Product picker | `CProductPickerDlg` | dialog |
| 21–22 | Price list list/editor, discount rule dialog | `CPriceListView`, `CDiscountRuleDlg` | list / dialog |
| 23 | Price inquiry (“what would this customer pay”) | `CPriceInquiryDlg` | modeless dialog |
| 24 | Stock inquiry | `CStockInquiryView` | list |
| 25–27 | Stock adjustment, inter-warehouse transfer, bin relocation | `CStockAdjustDlg`, `CStockTransferDlg`, `CBinMoveDlg` | dialogs |
| 28–31 | Stock-take wizard (scope, count, review, post) | `CStockTakeSheet` + 3 pages | wizard |
| 32 | Order list | `COrderListView` | list |
| 33 | Order form (header + line grid) | `COrderFormView` | form |
| 34 | Order line edit | `COrderLineDlg` | dialog |
| 35 | Allocation review | `CAllocationDlg` | dialog |
| 36 | Pick list view (print) | `CPickListView` | scroll view |
| 37 | Shipment entry | `CShipmentDlg` | dialog |
| 38 | Return authorisation | `CReturnAuthDlg` | dialog |
| 39 | EDI review | `CEdiReviewView` | list |
| 40 | EDI-exception order wizard | `COrderFromEdiSheet` + pages | wizard |
| 41–42 | Purchase-order list/form | `CPurchaseOrderListView`, `CPurchaseOrderFormView` | list / form |
| 43 | Receiving | `CReceivingDlg` | dialog |
| 44 | Re-order suggestions | `CReorderView` | list |
| 45–46 | Invoice list/form (print) | `CInvoiceListView`, `CInvoiceFormView` | list / form |
| 47 | Payment entry with allocation grid | `CPaymentDlg` | dialog |
| 48 | Customer account inquiry | `CCustomerAccountView` | list |
| 49 | Report parameters | `CReportParamsDlg` | dialog |
| 50 | Report view (10 reports) | `CReportView`, `CReportDoc` | scroll view + print |
| 51 | System parameters | `CParameterDlg` | dialog + `CTreeCtrl` |
| 52 | Warehouses & bins | `CWarehouseDlg` | dialog |
| 53 | Tax / terms / UoM / reason codes maintenance | `CCodeTableDlg` (generic, 4 modes) | dialog |
| 54 | Fiscal periods | `CFiscalPeriodDlg` | dialog |
| 55 | User administration (+ edit) | `CUserAdminDlg`, `CUserEditDlg` | dialogs |
| 56 | Role/permission editor | `CRolePermissionDlg` | dialog + `CTreeCtrl` |
| 57 | Audit list + filter | `CAuditListView`, `CAuditFilterDlg` | list / dialog |
| 58 | Backup / restore & archive | `CBackupDlg` | dialog + progress |
| 59 | Change password | `CChangePasswordDlg` | dialog |
| 60 | Options (3 pages) | `COptionsSheet` | property sheet |
| 61 | Loan-free **Calculator-style** modeless “Quick quote” | `CQuickQuoteDlg` | modeless dialog |
| 62 | About / system info | `CAboutDlg` | dialog |
| 63 | Price book (SDI) main view | `CPriceBookView`, `CQuoteBasketBar` | list view + dialog bar |
| 64 | Admin tool main + 4 tab pages | `CAdminDlg`, `CAdminDbPage`, `CAdminServicePage`, `CAdminScriptPage`, `CAdminDiagPage` | dialog + pages |

### 9.3 Control coverage (each genuinely used)

`CButton` (push, check, radio groups, owner-draw), `CEdit` (single, multiline, password, numeric/currency subclasses), `CStatic` (text, icon, owner-draw status lamp), `CComboBox` (drop-down list, drop-down with `SetItemData`), `CListBox`, `CCheckListBox`, `CListCtrl` (report mode with check boxes, in-place editing, custom draw, image lists, sorting, `LVS_OWNERDATA` virtual mode for the 600-product list), `CTreeCtrl` (navigator, categories, roles, parameters), `CTabCtrl`, `CSpinButtonCtrl`, `CSliderCtrl`, `CProgressCtrl`, `CDateTimeCtrl`, `CMonthCalCtrl`, `CIPAddressCtrl` (Admin), `CRichEditCtrl`, `CToolBar`, `CReBar`, `CStatusBar`, `CDialogBar`, `CImageList`, `CToolTipCtrl`, `CSplitterWnd`, `CScrollBar` (via `CScrollView`), popup `CMenu` context menus.

### 9.4 UI behaviour rules

- DDX/DDV for formatting and basic limits, then business tier for authoritative validation; consistent `CErrorPresenter::Show(CException*)` (`MB_ICONEXCLAMATION` for business errors, `MB_ICONSTOP` for system errors); focus returns to the offending control and selects its text.
- Deliberate tab order (`WS_TABSTOP`, `WS_GROUP`), mnemonics, correct default/cancel buttons, dialogs centred, sizable dialogs use `CResizeHelper`.
- Long operations (> ~300 ms) on `AfxBeginThread` workers with `PostMessage` progress; short ones use `CWaitCursor`. Prevent double-submit (`m_bBusy`); dirty-state prompts on close.
- Layout must be usable at **800×600** with small fonts (96 DPI); dialog units not pixels; use the classic “MS Sans Serif 8” dialog font (`FONT 8, "MS Sans Serif"`), **no** visual-styles manifest.
- Currency and date formats through helpers (`CMoney::Format` over `COleCurrency`, `CDateUtil`); internal dates ISO, display via system locale (`GetDateFormat`, `GetCurrencyFormat`).
- Home view refreshes on a 60-second `SetTimer` and on `WM_MDMS_DATA_CHANGED`.

### 9.5 Message-map and handler floors (for meaningful analysis)

| Metric | Minimum |
|---|---|
| `BEGIN_MESSAGE_MAP` blocks | 100 |
| Message-map entries (all `ON_*`) | 800 |
| `ON_COMMAND` / `ON_COMMAND_RANGE` | 150 |
| `ON_UPDATE_COMMAND_UI` | 70 |
| `ON_NOTIFY` / `ON_NOTIFY_REFLECT` / `ON_NOTIFY_RANGE` | 80 |
| `ON_BN_CLICKED`, `ON_EN_CHANGE`, `ON_CBN_*`, `ON_LBN_*`, `ON_LVN`-style via `ON_NOTIFY` | 220 |
| `ON_MESSAGE` / `ON_REGISTERED_MESSAGE` (custom `WM_APP+n`) | 25 |
| `ON_WM_*` (timer, size, paint, ctlcolor, contextmenu, destroy…) | 110 |
| `DoDataExchange` implementations | 55 |
| `DDX_*`/`DDV_*` calls | 350 |

Every handler must contain real logic (no handler whose only effect is `Invalidate()` or a message box).

### 9.6 Printing

`CView::OnPreparePrinting` → `DoPreparePrinting`; `OnBeginPrinting` computes pagination from `CPrintInfo::m_rectDraw` and `GetDeviceCaps`; `OnPrint` draws header/body/footer with `CFont::CreatePointFont`; invoices include a logo bitmap (`CBitmap::LoadBitmap` + `StretchBlt`), address blocks, line table, totals; print preview works (default MFC `CPreviewView`) with a custom preview toolbar string.

### 9.7 Help

HTML Help sources in `help/` (`MeridianDMS.hhp`, `.hhc` contents, `.hhk` index, ≥ 20 `.htm` topics with context IDs `HIDD_*` for each dialog; `help\HTMLDefines.h`). The `.chm` cannot be compiled without HTML Help Workshop: ship the sources plus `docs\user-guide.htm` fallback and say so in README.

### 9.8 Resource files and ID registry (build-break prevention)

Per EXE project: `X.rc`, `resource.h`, `res\X.rc2` (non-editor resources: `VERSIONINFO` strings, custom resources), `res\*.ico/.bmp/.cur`, `X.clw` (ClassWizard database — generated, same class/handler lists as the code), and for DLLs `X.def` and `X.rc` with `VERSIONINFO`.

1. **Single source of truth:** `tools/resource_registry.py` regenerates each `resource.h` from `tools/resources.json` (all `IDD_*`, `IDC_*`, `ID_*`, `IDS_*`, `IDR_*`, `IDB_*`, `IDI_*`, `IDM_*`, `HIDD_*`). Standard ranges: resources 101–999, controls 1000+, commands 32771+ (`ID_` ≤ 0xDFFF), `_APS_NEXT_RESOURCE_VALUE/COMMAND_VALUE/CONTROL_VALUE/SYMED_VALUE` greater than every used ID; no collisions inside a namespace; control IDs globally unique (easier to analyse).
2. `.rc` written in VC6 shape: `//Microsoft Developer Studio generated resource script.`, `#include "resource.h"`, `#define APSTUDIO_READONLY_SYMBOLS` blocks including `afxres.h`, `DIALOG DISCARDABLE` templates (DIALOG, not DIALOGEX, except where extended styles are needed), `MENU`, `ACCELERATORS`, `STRINGTABLE`, `TOOLBAR` (VC6 ≥ 6.0 supports `TOOLBAR` resource), `BITMAP`, `ICON`, `VERSIONINFO`, `TEXTINCLUDE 1/2/3`, `#ifndef APSTUDIO_INVOKED #include "res\X.rc2"`. It must open in the VC6 Resource Editor and in modern VS.
3. `.rc` encoding: **ASCII / Windows-1252 only** (`#pragma code_page(1252)`), CRLF line endings; no non-ASCII characters.
4. Every dialog control referenced by `DDX_*`/`GetDlgItem` exists in the template with the same `IDC_*`; every `ON_COMMAND` ID exists in `resource.h` and in a menu/toolbar/accelerator (or is marked `// routed:`); every document template `IDR_*TYPE` has menu, icon, accelerators and a doc-string entry.
5. DLL resources (shared dialogs, strings) are reachable because each DLL calls `Init<Xxx>()` → `new CDynLinkLibrary`; resource IDs of DLLs live in a **non-overlapping range** (Common 6000–6999, Data 7000–7999, Business 8000–8999).

---

## 10. Inter-window communication and event handling

Implement, document in `docs/messaging.md` (diagram + table) and exercise all of:

| Mechanism | Where |
|---|---|
| Command routing (view → document → child frame → main frame → app) | `ID_FILE_PRINT`, `ID_EDIT_REFRESH`, `ID_VIEW_NAVIGATOR`, `ID_APP_ABOUT`; one `OnCmdMsg` override forwarding to a child object |
| Document → views | `UpdateAllViews(pSender, lHint, pHint)` with `CHintObject` (`HINT_RELOAD`, `HINT_ROW_UPDATED`, …) |
| Custom messages (`MdmsMessages.h`) | `WM_MDMS_DATA_CHANGED` (wParam entity enum, lParam id), `WM_MDMS_STOCK_CHANGED`, `WM_MDMS_ORDER_CHANGED`, `WM_MDMS_USER_LOGGED_OUT`, `WM_MDMS_JOB_PROGRESS`, `WM_MDMS_JOB_DONE`, `WM_MDMS_STATUS_TEXT`, `WM_MDMS_PICKER_RESULT`, `WM_MDMS_OPEN_ENTITY`, `WM_MDMS_SESSION_WARN`, `WM_MDMS_APPLY_QUOTE`; plus `RegisterWindowMessage("MeridianDMS.Broadcast")` |
| Event hub | `CEventHub::Subscribe(evt, hWnd)` / `Publish(evt, id)` posts to each subscribed `HWND` (`IsWindow` check), guarded by `CCriticalSection` |
| Dialog ↔ parent | Modal pickers return through accessors; modeless `CQuickQuoteDlg`/`CPriceInquiryDlg` talk to the owner with `SendMessage` (a documented smell) |
| Cross-process | `WM_COPYDATA` client ↔ price book; named mutex single instance |
| Worker thread → UI | `AfxBeginThread` + `::PostMessage` only; payload heap struct freed by receiver |
| Timers | idle logout, dashboard refresh, status clock |
| Control notifications | `LVN_*`, `TVN_*`, `TCN_SELCHANGE`, `NM_CUSTOMDRAW`, `DTN_DATETIMECHANGE`, `MCN_SELCHANGE`, `UDN_DELTAPOS`, `EN_CHANGE`, `CBN_SELCHANGE`, `BN_CLICKED`, `NM_RCLICK` |
| Reflection | `ON_CONTROL_REFLECT`, `ON_NOTIFY_REFLECT`, `ON_WM_CTLCOLOR_REFLECT` in ≥ 3 subclassed controls |
| OLE drag-and-drop | product → category tree; grid rows → clipboard |

Each message documents sender, receivers, payload and ownership.

---

## 11. Error handling, logging and diagnostics

- Business and data code throw MFC exceptions by pointer (`CMdmsException` hierarchy: `CValidationException`, `CBusinessRuleException`, `CSecurityException`, `CDataAccessException`, `CNotFoundException`, `CConcurrencyException`, `CConfigException`, each with `m_nCode`, message, optional field). Data layer wraps `CDBException` (native error + SQLSTATE) and `_com_error` (ADO). UI catches at the handler boundary through `CErrorPresenter`; every `catch` deletes the exception (`e->Delete()`); no bare `catch (...)` without logging.
- Transactions: `CTransactionScope` (`CDatabase::BeginTrans/CommitTrans/Rollback`, rollback in destructor unless committed). Jet profile uses the same scope.
- Startup failures (missing INI, ODBC DSN absent, DB unreachable) → clear dialog with “Open Admin tool” and “Retry”.
- `CMdmsApp::ProcessWndProcException` override logs and shows a recoverable message.
- `CLogger`: levels `DEBUG|INFO|WARN|ERROR`, daily rolling file `logs\mdms-YYYYMMDD.log`, format `2001-09-14 09:12:44 [INFO ] [T0F2C] [user@WH01] Component - message`, `CCriticalSection`-protected, retention by config; service additionally writes NT Event Log. Log service-call start/end with elapsed ms (`CServiceTimer`), exceptions, logins, EDI/job steps, SQL timing. **Never** log passwords, salts or hashes.
- `samples\logs\` holds three clearly-labelled synthetic logs; the application never reads them as state.

---

## 12. Configuration

```text
config/
  MeridianDMS.ini     -- client + service settings (below)
  permissions.ini     -- default role -> permission seed
  reports.ini         -- titles, column widths, footers
  MeridianDMS.reg     -- registry template (install keys, file associations)
```

```ini
[General]
Profile=JET                 ; JET | SQLSERVER
Warehouse=WH01
IdleLogoutMinutes=30
MaxFailedLogins=5
PageSize=100
[Database]
DSN=MeridianDMS
UID=mdms_app
PWD=<set-by-admin-tool>
LoginTimeoutSeconds=15
QueryTimeoutSeconds=60
[Paths]
LogFolder=logs
ExportFolder=exports
EdiInbox=\\SRV\MDMS\EDI\in
EdiArchive=\\SRV\MDMS\EDI\archive
AccountingExport=\\SRV\MDMS\Exports
[Limits]
CreditLimitMax=1000000.00
PriceOverrideBelowCostNeedsReason=1
PoApprovalThreshold=5000.00
OverReceiptTolerancePercent=5
[Service]
EdiPollMinutes=5
BackorderAllocationMinutes=60
NightlyTime=01:30
[Debug]
Enabled=0
FailAllocationAfterReserve=0
```

`CConfig` is the only INI reader and validates ranges; user UI state lives in the registry.

---

## 13. Deployment, installer and operations (2001 style)

- `setup\MeridianDMS.iss` (Inno Setup 2.0-style): copies EXEs/DLLs, `MFC42.DLL`/`MSVCRT.DLL` only if absent (documented redistributables), checks MDAC ≥ 2.6 (registry `HKLM\SOFTWARE\Microsoft\DataAccess\FullInstallVer`), creates DSN via `MdmsAdmin /silent`, registers service on request, creates Start-menu icons, file associations, uninstall entries.
- `scripts\*.bat` for build, test, package, DB setup (`osql -E -i …`), service install/remove, log purge, backup (`osql BACKUP DATABASE`, or `copy` of the `.mdb`).
- Docs: `installation-guide.md`, `operations-guide.md`, `troubleshooting-guide.md`, `network-and-firewall-matrix.md`, `backup-and-restore.md`, `edi-file-format.md`.
- `inventory\`: `deployment-profile-client-win2000.md`, `deployment-profile-server-win2000.md`, `deployment-profile-standalone-jet.md`, `fingerprints.md`, `dependency-manifest.csv` — **synthetic** (hosts under `example.test`, documentation IP ranges `192.0.2.0/24`); state they are profiles, not claims of installation.

---

## 14. Build system, scripts and CI

### 14.1 Authentic VC6 build files (single source of truth)

- `Meridian.dsw` — workspace listing the eight projects with `Project_Dep_Name` dependencies: `MdmsCommon` ← `MdmsData` ← `MdmsBusiness` ← (`MdmsClient`, `MdmsService`, `MdmsTests`); `MdmsPriceBook` and `MdmsAdmin` depend on `MdmsCommon` (+ `MdmsBusiness` for Admin).
- One `.dsp` per project in genuine VC6 format (`# Microsoft Developer Studio Project File - Name="..." - Package Owner=<4>`, `CFG` blocks for `Win32 Debug` and `Win32 Release`, `# PROP` lines, `# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /Yu"stdafx.h"`, `# ADD LINK32 ...`, `# Begin Group "Source Files"` / `"Header Files"` / `"Resource Files"`, per-file `SOURCE=` entries, `/Yc"stdafx.h"` on `StdAfx.cpp`). Extension DLLs add `/D "_AFXEXT" /D "_USRDLL"`; the service and tests are console/`Windows` subsystem as appropriate.
- ClassWizard database `Project.clw` per GUI project (`[General Info]`, `[CLASSWIZARD]` class list) so the project opens cleanly in Developer Studio.
- Generate `.dsw/.dsp/.clw` with `tools/generate_vc6_projects.py` (scans folders; writes CRLF; ASCII only). Never hand-maintain file lists.
- Output: `bin\Debug\` and `bin\Release\`; intermediates `obj\<Project>\<Config>\`. Post-build step copies DLLs next to the EXEs.
- Link libraries: `odbc32.lib odbccp32.lib version.lib winmm.lib advapi32.lib shlwapi.lib mapi32.lib`-free (MAPI is late-bound), `htmlhelp.lib` optional (HTML Help is late-bound).

### 14.2 Compatibility build profile

As §3.6: `tools/generate_compat_projects.py` reads the `.dsp` file lists and writes `compat/vs2022/Meridian.sln` + `.vcxproj` + `.filters`. `Compat2001.h` (in `MdmsCommon\include`) holds the **only** conditional code (`#if _MFC_VER < 0x0700`) — e.g. `UINT_PTR_COMPAT`, `DWORD_PTR_COMPAT`, the `OnTimer`/`OnNcHitTest` signature typedefs, and `for`-scope handling. List every conditional in `docs/known-limitations.md`.

### 14.3 Scripts

```text
scripts/
  build-vc6.bat           -- msdev Meridian.dsw /MAKE "ALL - Win32 Release" /REBUILD ; exits with errorlevel
  build-compat.bat        -- vswhere + msbuild compat\vs2022\Meridian.sln /p:Configuration=Release /p:Platform=Win32
  run-tests.bat           -- build + MdmsTests.exe (Jet profile), returns its exit code
  run-client.bat          -- starts MeridianDMS.exe with working directory set to bin\
  setup-jet.bat           -- MdmsAdmin /silent /createjet
  setup-sqlserver.bat     -- osql -E -S %1 -i schema.sql ... (SQL Server 2000 tools; sqlcmd on later versions)
  reset-database.bat
  service-install.bat / service-remove.bat   -- MdmsSched /install , /remove
  check-environment.bat   -- reports msdev/msbuild, MFC libs, MDAC version (registry), ODBC drivers (odbcad32 list), osql
  count-loc.bat           -- python tools\count_loc.py
  package.bat             -- stages dist\, runs ISCC setup\MeridianDMS.iss if present
```
Requirements: correct `ERRORLEVEL`, echo each step, quoted paths, no user-specific paths, 8.3-safe names not required. Post-build steps copy `config\`, `database\seed\`, `help\*.chm`.

### 14.4 CI workflow (always generate)

`.github/workflows/build.yml` on `windows-latest`: checkout → `microsoft/setup-msbuild` → `msbuild compat\vs2022\Meridian.sln /m /p:Configuration=Release /p:Platform=Win32` → run `bin\Release\MdmsTests.exe` → `python tools\verify_project.py` → `python tools\generate_reports.py` → upload `bin`, `docs\reports`. Comment in the file: the runner’s Visual Studio must include the MFC component; the VC6 profile cannot run in CI.

---

## 15. Target code size and allocation

Planning targets (non-blank, non-comment C++ LOC across `.h` + `.cpp`):

| Area | Approx. LOC |
|---|---:|
| MdmsCommon (entities, value types, constants, exceptions, logger, config, crypto, CSV, utilities, event hub) | 1,600 |
| MdmsData (connection manager, recordsets, DAOs, dialect adapter, ADO helper, transaction scope) | 2,300 |
| MdmsBusiness (services, pricing/allocation/credit engines, workflows, EDI, reports builders, audit) | 3,100 |
| Client framework (app, main frame, child frames, navigator bar, base views/dialogs/controls/helpers) | 1,700 |
| Client modules UI: customers, suppliers, catalogue/pricing | 1,700 |
| Client modules UI: inventory, orders & fulfilment, purchasing | 2,000 |
| Client modules UI: invoicing/receivables, reports & printing, admin, audit, EDI review | 1,700 |
| MdmsPriceBook (SDI), MdmsAdmin (dialog-based) | 600 |
| MdmsService (SCM glue, job runner, jobs) | 600 |
| MdmsTests | 1,000 |
| **Total target** | **≈ 15,000** (accept 12,500–18,000) |

`.rc` scripts (expected 3,000–4,500 lines), SQL, CSV seeds, INI/REG, `.dsp/.dsw`, batch, Python, HTML Help sources and Markdown are measured **separately**.

### 15.1 LOC measurement

`tools/count_loc.py` counts per language (C++ source, C++ headers, RC, SQL, INI/REG, batch, Python, HTML/HHP, Markdown, DSP/DSW, XML/vcxproj) → files, total, blank, comment, code. For C++ it handles `//`, `/* */` and string literals containing `//`. Excludes `bin/`, `obj/`, `compat/**/Debug|Release`, `dist/`, `database/seed/*.csv`, binary files. Output `docs/reports/metrics.json` plus a console table. Generated files (e.g. `resource.h`, seed SQL) are counted separately and labelled “generated”. **Never quote an achieved LOC number without running this script on the final tree.**

---

## 16. Analysis and migration-readiness assets (mandatory)

Generated from the real source by scripts in `tools/` (not typed by hand) into `docs/catalog/` and `docs/reports/`; narrative documents are hand-written.

| Artefact | Generator | Content |
|---|---|---|
| `screen-catalog.csv/.md` | `tools/generate_catalogs.py` | One row per dialog/view/page/pane: resource ID, MFC class, base class, kind (modal dialog, modeless, form view, list view, tree view, scroll view, property page, dialog bar, frame), module, `.rc` line, control counts by type, DDX variable count, message-map entry count, services called |
| `control-inventory.csv` | same | Every control of every template: dialog ID, control ID, Win32 class (`BUTTON`, `EDIT`, `SysListView32`, `SysTreeView32`, `SysTabControl32`, `SysDateTimePick32`…), MFC class, styles, bound member/DDX type, handlers |
| `message-map-catalog.csv` | same | Every `ON_*` entry: class, macro, ID/message, handler, file, line, handler LOC |
| `menu-command-catalog.csv` | same | Menu path → command ID → handler class → service call(s) → permission code |
| `class-catalog.csv` | same | Class, base, layer (UI / Business / Data / Domain / Infrastructure / Service), project, file, #methods, #members, LOC |
| `dependency-matrix.csv/.md` | same | `#include`/class-reference based module→module and layer→layer counts with violation flags |
| `service-api-catalog.csv` | same | Each exported service method: signature, throws, permission, DAOs used, tables touched, caller screens; a **“future endpoint candidate”** column (name only, nothing implemented) |
| `dao-sql-catalog.csv` | same | Each DAO/recordset method → SQL text pattern, tables, read/write, transaction scope |
| `workflow-catalog.md` | hand + verified | ≥ 14 workflows (§16.1) |
| `business-rules.csv` | hand | ID, rule, enforcing class::method, covering test (≥ 60 rules) |
| `legacy-pattern-register.md` | hand | Smells of §4.6 plus other MFC-era migration hazards (modal `DoModal` logic, global `theApp`/session state, `GetParent()` coupling, DDX side effects, owner-draw, `OnIdle`, thread→UI marshalling, print/preview, registry/INI, OLE drag-drop, `WM_COPYDATA`, NT service, direct 2-tier SQL) with location and neutral modern-equivalent note |
| `traceability-matrix.md/.csv` | generator + hand | Screen → handler → service method → DAO method → SQL/table; plus *React component candidate* and *REST resource candidate* columns (labels only) |
| `docs/dependency-and-technology-inventory.md` | hand + generated | Every platform dependency (MFC42, MSVCRT, COMCTL32 5.81, RICHED20, MDAC 2.6, ODBC drivers, ADO 2.6, SQL Server 2000, Jet 4.0, CryptoAPI, MAPI, HTML Help, SCM, Event Log) with version, purpose, bundled/external, redistributable status |
| `docs/complexity-report.md` | `tools/complexity.py` | Per-function approximate cyclomatic complexity (`if/for/while/case/&&/||/?:/catch`), top-20 hot spots, averages/max per layer |
| `docs/reports/tech-stack-report.html`, `project-summary.html` | `tools/generate_reports.py` | §20 |

### 16.1 Workflows to implement and document (≥ 14)

1 Login → lockout → idle logout. 2 Customer onboarding wizard. 3 Credit hold/release. 4 Product create → price list entry → catalogue re-parenting by drag-and-drop. 5 Quote → order → confirm (credit check, pricing). 6 Allocation (full/partial/back-order) → pick list → ship (partial) → invoice. 7 Return authorisation → credit note → restock. 8 Purchase order draft → approval → send → partial receipt → close (costing update). 9 Inter-warehouse transfer (ship → receive). 10 Stock-take wizard → variance adjustment. 11 Payment entry → allocation → reversal. 12 Month-end: close fiscal period, aged receivables, statements, accounting export. 13 EDI inbound file → batch → exceptions → order (service + client review wizard). 14 Nightly re-order suggestions → PO conversion. 15 Price book export (`.mpb`) → offline quote (`.mqr`) → client import → order. 16 User/role administration with last-admin protection.

### 16.2 Coupling targets (reported honestly, not forced)

UI→Business call sites ≥ 250; UI→Data direct references **0**; Business→Data ≥ 150; Business→UI **0**; Common→anything above **0**; deliberate violations (§4.6) listed by name.

---

## 17. Repository layout

```text
Meridian/
├── README.md  CHANGELOG.md  LICENSE  .gitignore
├── Meridian.dsw                       (VC6 workspace)
├── compat/vs2022/ Meridian.sln + *.vcxproj + *.filters   (generated)
├── .github/workflows/build.yml
├── MdmsCommon/   MdmsCommon.dsp .def  StdAfx.h/.cpp  Compat2001.h  Domain/ Infrastructure/ Exceptions/
├── MdmsData/     MdmsData.dsp  .def   Connection/ Recordsets/ Dao/ Dialect/ Ado/
├── MdmsBusiness/ MdmsBusiness.dsp .def Services/ Rules/ Workflows/ Edi/ Reports/ Security/
├── MdmsClient/   MdmsClient.dsp .clw .rc resource.h res/(rc2, ico, bmp, cur)
│     MeridianDMS.h/.cpp  MainFrm  ChildFrm  StdAfx
│     UI/Common/ UI/Login/ UI/Home/ UI/Customer/ UI/Supplier/ UI/Catalog/ UI/Pricing/ UI/Inventory/
│     UI/Orders/ UI/Purchasing/ UI/Invoicing/ UI/Reports/ UI/Admin/ UI/Audit/ UI/Edi/
│     Documents/
├── MdmsPriceBook/ (SDI)   MdmsAdmin/ (dialog)   MdmsService/ (NT service + .mc message file)   MdmsTests/ (Unit/ Integration/)
├── config/       (MeridianDMS.ini, permissions.ini, reports.ini, MeridianDMS.reg)
├── database/     (sqlserver/, jet/, seed/*.csv, README.md)
├── help/         (HTML Help Workshop sources: .hhp .hhc .hhk .htm)
├── setup/        (MeridianDMS.iss)
├── scripts/  tools/  data/(.gitkeep)  samples/(logs/, edi/in/, price-books/)
├── docs/         architecture.md  module-catalog.md  data-dictionary.md  messaging.md  memory-ownership.md
│     installation-guide.md  operations-guide.md  troubleshooting-guide.md  network-and-firewall-matrix.md
│     backup-and-restore.md  edi-file-format.md  test-plan.md  test-results.md  known-limitations.md
│     build-progress.md  delivery-report.md  dependency-and-technology-inventory.md  complexity-report.md
│     catalog/  reports/
└── inventory/    (deployment-profile-client-win2000.md, deployment-profile-server-win2000.md,
                   deployment-profile-standalone-jet.md, fingerprints.md, dependency-manifest.csv)
```

---

## 18. Testing, static verification and the compile-fix loop

### 18.1 Automated tests (`MdmsTests.exe`)

Dependency-free harness (`CTestCase`, `TEST_ASSERT`, `TEST_EQUAL`, `TEST_THROWS(ExType, expr)`, `CTestRunner` printing PASS/FAIL and a summary; exit code = number of failures capped at 255). Initialise MFC with `AfxWinInit`. Default run uses the **Jet profile** with a freshly created temporary `.mdb` and the seed CSVs; SQL Server tests run only when `MDMS_TEST_SQL=1`.

- **Unit (≥ 80):** `COleCurrency` rounding helpers; SKU/barcode check-digit; customer/product validators; credit exposure calculation; pricing precedence and quantity breaks; UoM conversion; allocation engine policies (full, partial, none, back-order); costing (weighted average); numbering; MD5/salt hashing and lockout; CSV quote/escape round-trip; INI parsing; date/period helpers; EDI record parser; `.mpb`/`.mqr` round-trip; fixed-width accounting export record layout; permission checks per role.
- **Integration (≥ 30):** seed load counts and FK integrity; customer CRUD + hold/release; product CRUD + re-parent; order create → confirm → allocate → pick → ship → invoice with stock and ledger checks; partial shipment; return → credit note; PO → receive → cost update; transfer ship/receive; stock-take variance; payment allocation and reversal; fiscal-period close blocks posting; optimistic-concurrency conflict (two connections); **transaction rollback test** (injected failure after allocation reserve → no partial rows); audit rows for each mutating service; auditor cannot mutate (`CSecurityException`); EDI file → batch → exceptions; re-order suggestion; leak check with `CMemoryState` difference.
- **SQL Server profile (optional):** connect, schema version, stored procedures, triggers (non-negative stock), dialect differences.
- Every rule in `business-rules.csv` names a covering test; the verifier checks the test exists.

### 18.2 Static verifier — `tools/verify_project.py` (must exist, be run after every phase, exit non-zero on error)

1. **Project completeness:** every `.cpp/.h/.rc/.ico/.bmp` under a project folder is in its `.dsp` (and vice-versa); `.dsw` lists all projects with correct dependencies; compat `.vcxproj` lists equal the `.dsp` lists; `.clw` classes exist.
2. **Includes:** every `#include "x.h"` resolves; `StdAfx.h` is the first include of every `.cpp` (except `StdAfx.cpp` rules); VC6-style include guards (`#if !defined(AFX_…_INCLUDED_)` + `#pragma once`) in every header; no `using namespace` in headers.
3. **Resource consistency:** every `IDD_/IDC_/ID_/IDS_/IDR_/IDB_/IDI_/IDM_` used in code exists in that project’s `resource.h`; every ID in `.rc` exists in `resource.h`; no duplicate values within a namespace; `_APS_NEXT_*` greater than all IDs; every `DDX_*` control ID exists in its dialog template; every dialog class `IDD` has a template; every `IDR_` doc-template ID has menu + icon + doc-string; every `ON_COMMAND` ID is on a menu/toolbar/accelerator or marked `// routed:`.
4. **Message maps:** `BEGIN_MESSAGE_MAP`/`END_MESSAGE_MAP` pairs; `DECLARE_MESSAGE_MAP` present; handlers use the **qualified `&CClass::OnX` form**; every handler named in a map is declared (`afx_msg`) and defined; every `afx_msg` method is referenced by a map; `DECLARE_DYNCREATE/IMPLEMENT_DYNCREATE` and `DECLARE_SERIAL/IMPLEMENT_SERIAL` pairs match; ClassWizard markers balanced (`//{{AFX_MSG(` … `//}}AFX_MSG`).
5. **Layering (§4.5):** forbidden includes/tokens per layer (Client→`afxdb.h`/Data headers/`CDatabase`/`CRecordset`/`SQL*`; Business→`CWnd`/`CDialog`/`AfxMessageBox`/`CDatabase`; Common→anything above; Data→UI).
6. **Period authenticity (VC6 profile):** error on use of any token in the §3.3 *Forbidden* list (`CDialogEx`, `CMFC*`, `nullptr`, `auto`, lambdas `[` `](`, range-for, `override`, `_s` CRT functions, `strsafe.h`, `Tokenize`, `.Trim()`, `long long`, `std::` containers/smart pointers, `CDaoDatabase`, `CDaoRecordset`); error on post-2001 headers; `for (int` loop-variable redeclaration within a function; `catch (…)` without logging.
7. **Placeholder scan:** fail on `TODO|FIXME|XXX|not implemented|NotImplemented|TBD|placeholder|stub` (case-insensitive) in source; empty handler bodies; handlers whose only statement is `AfxMessageBox`.
8. **Syntax sanity:** brace/paren balance ignoring strings/comments; files end with a newline; CRLF in `.rc/.dsp/.dsw`; ASCII-only source (or documented code page).
9. **Seed data:** CSV row counts meet §6.2 minima; every FK value exists in its parent CSV; SQL seed files agree with CSV counts.
10. **Docs and catalogs** present per §16/§17; reports newer than the latest source change.
11. **Metric floors:** §9.5 map counts, §9.2 UI surfaces (≥ 60), §6.1 tables (≥ 45), §16.1 workflows, §15 LOC range — warnings in early phases, errors in the final phase.

Print a summary table (check → pass/fail → findings). Fix all errors before moving on.

### 18.3 Compile-and-fix loop (when a Windows build environment exists)

```text
1. scripts\check-environment.bat
2. VC6:    scripts\build-vc6.bat           (msdev /MAKE "ALL - Win32 Debug")
   Modern: scripts\build-compat.bat Debug  (msbuild compat\vs2022\Meridian.sln)
3. Group errors by file; fix root causes first (resource.h, StdAfx.h, Compat2001.h, headers, then .cpp); rebuild.
4. Repeat to 0 errors; build Release; run scripts\run-tests.bat (must exit 0).
5. Launch bin\MeridianDMS.exe with the Jet profile and walk scenarios 1-8 of §18.4 at minimum.
```

If **not** on Windows: run only the static verifier, say plainly “L1 not executed”, and give the exact Windows commands. Do not substitute a Linux/g++ shim and call it a build.

Known pitfalls to pre-empt: build order of Extension DLLs and `.lib` linking; `_AFXEXT` only in DLL projects; `AFX_MANAGE_STATE(AfxGetStaticModuleState())` is **not** needed for Extension DLLs (do not add it); every DLL project uses `/MD` or `/MDd` consistently; `CDynLinkLibrary` + `Init…()` so DLL resources load; dialog templates in the EXE project; `ON_NOTIFY` handler signature `(NMHDR*, LRESULT*)`; `ON_MESSAGE` returns `LRESULT`; `CRecordset` needs `DoFieldExchange`, `m_nFields`, `GetDefaultConnect/GetDefaultSQL`; ODBC connections are not thread-shareable; `DoModal` re-entrancy guarded by a busy flag; workers never touch `CWnd`; ANSI/MBCS `TCHAR` hygiene (`_tcs*`, `%I64d`); `COleCurrency` needs `AfxOleInit` for some conversions; `AfxInitRichEdit` before creating rich edit controls; `CReBar` requires `ICC_COOL_CLASSES`; `InitCommonControls` for COMCTL32 5.81.

### 18.4 Acceptance scenarios (document in `docs/test-plan.md`; record outcomes in `docs/test-results.md`)

1. Login as order clerk; open customer list; filter; open detail; switch every tab.
2. Run the new-customer wizard; new customer appears in open lists without manual refresh.
3. Create a product, add it to a price list, drag it to another category in the catalogue tree.
4. Enter a sales order with 5 lines, change qty/price in the grid, confirm (credit check passes); repeat with a customer over limit → blocked; supervisor override with reason.
5. Allocate with insufficient stock → partial allocation + back-order; receive a PO → back-order allocated.
6. Print pick list (preview), ship partially, create invoice; stock, order status and receivables update in open windows.
7. Return a shipped line; credit note issued; restock occurs.
8. Enter a payment; auto-allocate oldest-first; reverse it.
9. Run aged receivables on a worker thread (UI stays responsive, progress dialog cancellable); export CSV with commas/quotes in a name.
10. Stock-take wizard with variances; adjustments audited.
11. Auditor logs in: mutating menus disabled; audit filter and export work.
12. Admin: create user, assign role, edit role-permission tree, reset password; last-admin protection.
13. Drop an EDI file into `samples\edi\in`; run `MdmsSched /console`; batch appears in client EDI review; fix an exception through the wizard.
14. Export a price book `.mpb`; open it in `MdmsPriceBook` (double-click association); build `.mqr`; import into client.
15. `MdmsAdmin`: create Jet DB, create DSN, run seed, install/start/stop/remove the service.
16. Idle timeout (set to 1 min) → warning → auto-logout. Second launch activates the existing window.
17. Switch to SQL Server profile and repeat scenarios 1–8 (if available).
18. Wrong DSN/credentials → clear error with “Open Admin tool” option.

---

## 19. Implementation phases (each ends with a passing verifier and a repository in a consistent state)

Update `docs/build-progress.md` at the end of every phase (phase, files written, verifier result, open issues).

| Phase | Name | Work | Exit criteria |
|---|---|---|---|
| 0 | Plan and scaffold | Confirm environment (§18.3). Create folder tree (§17), `tools/verify_project.py`, `tools/generate_vc6_projects.py`, `tools/generate_compat_projects.py`, `tools/resources.json` skeleton, `Compat2001.h`, `.gitignore`. Generate empty-but-valid `StdAfx.h/.cpp` per project and the `.dsw/.dsp`. | Verifier runs; project files generate |
| 1 | Foundation (`MdmsCommon`) | Constants, messages, exception hierarchy, value types (`CMoney` helpers over `COleCurrency`, `CDocNumber`), entities with `Serialize`, `CLogger`, `CConfig`, `CCrypto`, `CCsv`, `CEventHub`, DLL boilerplate. Schema SQL for both dialects, `generate_seed_data.py`, seed CSVs. First tests. | Layer rules pass; tests for Common pass if Windows build exists |
| 2 | Data access (`MdmsData`) | `CDbConnection`, `CTransactionScope`, `CSqlDialect`, recordsets, DAOs (all tables), `CAdoHelper`, optimistic concurrency. Jet profile first, SQL Server scripts second. | DAO integration tests (Jet) pass |
| 3 | Business (`MdmsBusiness`) | Auth/permissions, validators, customer/supplier/product/pricing/inventory/order/allocation/fulfilment/purchasing/invoice/receivables/admin/audit services, EDI parser, report data builders. Complete unit and integration test list (§18.1). | Business tests pass; business-rule catalog started |
| 4 | Client shell | `CMeridianApp`, main frame, child frames, navigator bar, status bar, toolbars, menus, accelerators, About, Options, login, home dashboard, base views/dialogs/controls, resource registry + `.rc`. | App launches to the dashboard (if buildable); first screens work end to end |
| 5 | Customers, suppliers, catalogue, pricing UI | Lists, form views with tabs, wizard, splitter + tree view, OLE drag-and-drop, price-list editor. | Scenarios 1–3 |
| 6 | Inventory, orders, purchasing UI | Stock views and wizards, order form view with line grid, allocation, pick list, shipment, returns, PO and receiving. | Scenarios 4–7, 10 |
| 7 | Invoicing, receivables, reports | Invoices, payments + allocation, statements, aging, 10 reports with print preview and CSV, worker-thread report build. | Scenarios 6, 8, 9 |
| 8 | Administration, audit, companions | Admin dialogs, user/role tree, audit UI, `MdmsPriceBook` (SDI), `MdmsAdmin` (dialog-based), SCM service `MdmsSched` + jobs + EDI + EDI review UI, HTML Help project. | Scenarios 11–16 |
| 9 | SQL Server profile | `procedures.sql`, `triggers.sql`, dialect switches, ADO bulk paths, `osql` scripts, SQL Server tests. | Profile B documented; tests run if SQL Server available |
| 10 | Analysis assets and documentation | Run `generate_catalogs.py`, `complexity.py`, `count_loc.py`, `generate_reports.py`; write README, architecture, guides, deployment profiles, fingerprints, dependency inventory, legacy-pattern register, traceability matrix, known limitations, test plan/results, sample logs. | All files in §16 exist and are newer than the last source change |
| 11 | Final verification and handover | Verifier with final thresholds, compile/test loop (if Windows), scenario walkthrough (if desktop), final metrics, delivery report (§22). | §21 checklist ticked honestly |

If capacity is limited, **never silently drop a module**: reduce depth inside a module first (fewer seed rows, fewer report variants) and record every reduction in `docs/known-limitations.md` and the delivery report. When the work spans several turns, finish a whole phase before stopping and leave `docs/build-progress.md` accurate.

---

## 20. Technology Stack Report and Project Summary (generated from the real project)

Generate both with `tools/generate_reports.py` (Python 2.1-era syntax is **not** required; any Python 3 stdlib script is fine — it is tooling, not the application). Output is self-contained HTML (embedded CSS, no external assets). Every value comes from scanning the repository or reading the machine at generation time; anything not measured is labelled “not measured”. Never invent numbers or claim a build/test that did not run. Mirror the section structure of the two reference reports (Android tech-stack report, Wicket project summary), adapted to MFC; do not copy their content.

### 20.1 `docs/reports/tech-stack-report.html`

Title “Meridian DMS — Technology Stack Report”, prepared date, scope sentence (“based on repository source and configuration, not a security audit or a new build”).

1. **Header tiles:** C++ (VC6 dialect), MFC 4.2, COMCTL32 5.81, ODBC 3.51 + ADO 2.6, SQL Server 2000 / Jet 4.0, Windows 2000 target.
2. **Overview:** architecture strip `MFC views/dialogs → business DLL → data DLL → ODBC/ADO → SQL Server 2000 | Jet 4.0` and a paragraph stating that this is a native Win32 MFC application with 3 UI styles (MDI, SDI, dialog) plus an NT service.
3. **Application stack table** (Layer | Technology/configuration | Role and evidence with relative source links), one row for each row of §3.1.
4. **Architecture table:** the 4 layers + foundation of §4.1, project → DLL/EXE → MFC type → responsibility.
5. **MFC class inventory:** every MFC class actually used (count of occurrences, example file), alphabetical; flag any class outside the §3.4 allow-list as an error.
6. **Windows API / system dependency inventory:** registry, INI, SCM, event log, CryptoAPI, MAPI (late-bound), HTML Help (late-bound), `WM_COPYDATA`, mutex, clipboard, OLE drag-and-drop, `SQLConfigDataSource`, with evidence files.
7. **Dependencies table:** MFC42.DLL, MSVCRT.DLL, COMCTL32 5.81, RICHED20.DLL, ODBC DM 3.51, Jet ODBC driver, SQL Server ODBC driver, MDAC 2.6 (ADO 2.6), CryptoAPI, HHCTRL.OCX, MAPI32 — version, purpose, bundled vs. external; explicit line “No third-party libraries or ActiveX controls”.
8. **Build and operational considerations:** VC6 SP5 requirement and the compatibility profile (§3.6) with the *actual* toolset used; MBCS vs. Unicode note; unsupported on modern OS without compatibility shims; DSN requirement; SMB share requirement for Jet; password-hash weakness disclaimer; known limitations.
9. **Migration-relevant observations (neutral):** message-driven UI, DDX forms, Document/View, modal dialogs, owner-draw, print preview, native threads, direct 2-tier ODBC access, NT service, flat-file EDI, registry/INI config — each with the files where they occur.
10. **Scope of this report** and key-source-file list.

### 20.2 `docs/reports/project-summary.html`

1. **At a glance tiles:** source files, total lines, lines of code, C++ files, projects, classes, UI surfaces (dialogs + views + pages), controls, message-map entries, tables, workflows, tests (count and pass status or “not run”).
2. **Counting note:** included/excluded folders; generated artefacts (seed CSV/SQL, catalogs, `.dsp/.vcxproj`) counted separately.
3. **Languages table:** language | files | lines | blank | comment | code | share — C++ source, C++ headers, RC, SQL, INI/REG, DSP/DSW/CLW, XML/vcxproj, batch, Python (tooling), HTML/HHP, Markdown, Inno script; Total row.
4. **Components table:** component | files | lines | origin (hand-written/generated) for each project, SQL, resources, tests, tools, docs, build/CI.
5. **Structure metrics (C++):** classes/structs/interfaces; methods (regex estimate — say so); documents/views/frames/dialogs/property sheets/pages; `BEGIN_MESSAGE_MAP` blocks; message-map entries by macro type; `DDX_*`/`DDV_*` counts; resource counts (dialog templates, controls by type, menus and items, accelerators, string-table entries, toolbars, icons, bitmaps); exported classes per DLL; `AfxBeginThread` call sites; exception classes; `AfxMessageBox` call sites.
6. **Database metrics:** tables, FKs, indexes, CHECKs, stored procedures, triggers, views, seed rows per table, SQL lines per dialect.
7. **Complexity and coupling:** avg/max function complexity per layer, top-10 hot-spots, UI→Business and Business→Data counts, layer-violation list (must equal the documented smells), include-graph fan-in/fan-out top-10, largest files.
8. **Software and versions table:** “authored for” column (VC++ 6.0 SP5, MFC 4.2, MDAC 2.6, SQL Server 2000 SP1, Jet 4.0 SP5, Windows 2000 SP2, Inno Setup 2.0, HTML Help 1.3) and “verified with” column (toolset/OS/SQL actually used, read from the machine, or “not available in this environment”).
9. **Architecture block:** ASCII diagram from §4.1 with real folder names.
10. **Verification status table:** static verifier (result + date); compatibility build Debug/Release; authentic VC6 build; `MdmsTests` (n tests, pass/fail or not run); SQL Server profile; scenarios executed; known not-verified areas. **Honest status only.**
11. Footer: generation date, generator version, source path.

Style (both reports): IBM Carbon-flavoured — IBM Plex Sans with system fallback, Gray 10 page background, white cards, 1 px borders, no gradients, blue `#0f62fe` only for links/accents, responsive tables, print-friendly. Source links are relative (`../../MdmsClient/UI/...`).

---

## 21. Quality gates and definition of done

The project is complete only when every box can be ticked **with evidence or an explicit “not executed — reason”**.

**Structure and completeness**
- [ ] `Meridian.dsw`, 8 `.dsp`, `.clw` files, `.cpp/.h`, `.rc`, `resource.h`, `.rc2`, icons/bitmaps/toolbars, `.def` files, `.mc` message file exist and are mutually consistent (verifier checks 1, 4).
- [ ] Compatibility `.sln/.vcxproj` generated from the `.dsp` lists.
- [ ] Layout matches §17; naming per §7.2; README per Appendix B.

**Functionality**
- [ ] All 14 modules implemented; every menu item, toolbar button, navigator node and dialog button works; no placeholder text (verifier check 7).
- [ ] CRUD works for customers (full, incl. delete rule), suppliers, products, price lists, warehouses/bins, users, parameters, tax codes, periods; state-machine workflows work for orders, POs, invoices, payments.
- [ ] Allocation, partial shipment, back-order release, returns/credit notes, PO receiving, payment allocation and reversal behave per §5; atomic transactions proven by tests, including the injected-failure test.
- [ ] 10 reports with print preview + CSV; `.mpb`/`.mqr` round trip; EDI import via scheduler works; NT service installs, starts, stops, removes.
- [ ] Inter-window refresh (§10), modeless dialogs, OLE drag-and-drop and worker threads work.
- [ ] Authorization enforced in the business tier; UI reflects permissions.
- [ ] Jet profile works with no external server; SQL Server profile implemented behind the same DAO code (verified if available, otherwise flagged).

**Technology authenticity and analysability**
- [ ] Only the 2001 technology of §3 is used; no forbidden construct of §3.3 (verifier checks 8, 9); no class outside §3.4.
- [ ] SDI, MDI, dialog-based, extension DLLs, NT service all present; ≥ 60 UI surfaces; control coverage §9.3; message-map floors §9.5.
- [ ] Layering rules satisfied except the documented smells (verifier check 6).
- [ ] Catalogs and the two HTML reports are generated from the final tree; metrics are real.

**Quality**
- [ ] Verifier: 0 errors at final thresholds.
- [ ] If Windows + VS: compatibility build Debug and Release → 0 errors; `MdmsTests` exit 0; no `_CrtDumpMemoryLeaks`/MFC leak report on exit in Debug.
- [ ] No real credentials, personal data or endpoints; demo passwords fake and documented; password-hash weakness documented.
- [ ] Known limitations and untested claims documented.
- [ ] LOC measured by script and within range, or deviation explained.

**Seeded demo accounts (fake; document in README):** `clerk1`, `service1`, `whse1`, `purch1`, `credit1`, `salesmgr1`, `auditor1`, `admin` — password `Demo#2001` (not for production). Stored only as salted MD5 in seed data; document the algorithm (`MD5(salt + password)`, hex, fixed per-user demo salt) so C++ and Python generators agree, and add a unit test that verifies the seeded hash for `admin`.

---

## 22. Final delivery report (print in chat and save as `docs/delivery-report.md`)

Concise and honest:

1. What was generated: project list, folder summary, key numbers from `metrics.json` (files, LOC, classes, UI surfaces, controls, message-map entries, tables, workflows, tests).
2. The **technology stack and architecture in one page** (copy §3.1 summary + §4.1 diagram, with “authored for” vs. “verified with”).
3. Verification achieved (L0–L4 of §3.7) with exact commands and results; anything **not** executed and why; exact commands to run on Windows.
4. How to build, run and test (6–10 lines) and demo logins.
5. Deliberate legacy smells and where they are.
6. Known limitations, deviations and any reductions (§19 last paragraph).
7. Pointers to catalogs, reports and the traceability matrix for the next step. State clearly that **no React/REST work was started**.

---

## 23. Migration-readiness mapping guide (analysis only — do NOT implement migration)

The generated source must make these mappings *discoverable* in the catalogs; this table documents the intent so `generate_catalogs.py` can fill the “candidate” columns.

| MFC / Win32 construct | Where it appears | Future-mapping hint (not implemented here) |
|---|---|---|
| `CDialog` modal dialogs | Edit/entry/picker dialogs | React modal/form; `DoModal` result → promise/callback |
| `CFormView` + DDX/DDV | Detail screens | Page component with tabs; DDX variables → form state; DDV → client + server validation |
| `CListView`/`CListCtrl` report | Lists, inquiry, queues | Data table with sort/paging/filter; `LVN_*` → table events; custom draw → cell renderers |
| `CTreeView`/`CTreeCtrl` | Catalogue, navigator, role tree | Tree/side-navigation components |
| `CTabCtrl` | Detail tabs | Tab components with lazy data load |
| `CSplitterWnd` | Catalogue frame | Split-pane layout |
| `CPropertySheet` wizards | Onboarding, stock-take, EDI fix | Stepper component |
| OLE drag-and-drop | Re-parent product | HTML5 drag-and-drop / move action API |
| `CDateTimeCtrl`/`CMonthCalCtrl` | Dates | Date-picker components |
| Worker thread + `PostMessage` | Reports, EDI preview | Async job + polling/SSE progress endpoint |
| Menu/toolbar/accelerators/`ON_COMMAND` | Main frame | Router + toolbar + permission-gated actions |
| `ON_UPDATE_COMMAND_UI` | Enable/disable | UI state derived from permissions and selection |
| `UpdateAllViews` / `CEventHub` / `WM_MDMS_*` | Inter-window refresh | Shared state store, subscriptions, SSE/WebSocket |
| Print / preview / `OnDraw` | Invoices, reports, pick lists | Server-side PDF/CSV generation, print stylesheet |
| Business services (`C*Service`) | MdmsBusiness | REST resources/endpoints (see `service-api-catalog` “candidate” column) |
| DAOs, recordsets, SQL, stored procedures | MdmsData, database/ | Backend data layer behind services; stored procedures → service logic or retained DB logic |
| `CMdmsSession`, `CPermissionChecker` | Common/Business | Token authentication + RBAC middleware |
| INI + registry settings | Config | Environment config + user-preference API |
| NT service + EDI folder | MdmsSched | Background worker/queue + file or API ingestion |
| `.mpb`/`.mqr` files, `WM_COPYDATA`, `CreateProcess`, `ShellExecute`, MAPI | Windows integrations | Upload/download endpoints, e-mail service; no direct equivalent for desktop-only items (flag) |
| Single-instance mutex, file associations | Desktop-only | Not applicable on the web (flag) |

The traceability matrix (§16) must show, per screen, the chain *Screen → message handler → service method → DAO method → table/stored procedure*, so downstream agents can map screens to components and services to endpoints without re-reading all the code.

---

## Appendix A — Canonical MFC 4.2 / VC6 code patterns the agent must follow

Shape references, not code to paste unchanged.

### A.1 Application class (`InitInstance`, MDI)

```text
BOOL CMeridianApp::InitInstance()
{
    1. Single instance: CreateMutex(NULL, FALSE, "Meridian.DMS.SingleInstance"); if GetLastError()==ERROR_ALREADY_EXISTS
       -> FindWindow(class) -> SetForegroundWindow -> return FALSE.
    2. AfxEnableControlContainer() only if an OCX is hosted (not used);  AfxOleInit() (for drag-and-drop, clipboard);
       AfxInitRichEdit(); InitCommonControls();
    3. #ifdef _AFXDLL Enable3dControls() omitted (VC6 wizard emits it only for Win95-era; keep for authenticity, guarded by _MFC_VER < 0x0700).
    4. SetRegistryKey(_T("Meridian Supply")); LoadStdProfileSettings(8);   // MRU
    5. CConfig::Load(); CLogger::Instance()->Open(); log banner (version, profile, computer).
    6. InitMdmsCommon(); InitMdmsData(); InitMdmsBusiness();           // extension-DLL resource chain
    7. Open data layer: CDbConnection::Open() in TRY/CATCH -> on failure offer "Open Admin tool" / "Exit".
    8. Login: CLoginDlg dlg; if (dlg.DoModal() != IDOK) return FALSE;
    9. AddDocTemplate(new CMultiDocTemplate(IDR_CUSTOMERTYPE, RUNTIME_CLASS(CCustomerDoc), RUNTIME_CLASS(CChildFrame), RUNTIME_CLASS(CCustomerListView))); ... one per document type
   10. CMainFrame* pMainFrame = new CMainFrame; pMainFrame->LoadFrame(IDR_MAINFRAME); m_pMainWnd = pMainFrame;
   11. CCommandLineInfo cmdInfo; ParseCommandLine(cmdInfo); (subclass handles /profile:JET, /user:, /nosplash)
   12. pMainFrame->ShowWindow(m_nCmdShow); pMainFrame->UpdateWindow(); open Home view.
}
int CMeridianApp::ExitInstance() { close data layer; CLogger shutdown; return CWinApp::ExitInstance(); }
```

### A.2 Message-map and handler shape (ClassWizard style, qualified handler names)

```text
BEGIN_MESSAGE_MAP(CCustomerListView, CBaseListView)
    //{{AFX_MSG_MAP(CCustomerListView)
    ON_COMMAND(ID_CUSTOMER_NEW, &CCustomerListView::OnCustomerNew)
    ON_UPDATE_COMMAND_UI(ID_CUSTOMER_EDIT, &CCustomerListView::OnUpdateCustomerEdit)
    ON_NOTIFY_REFLECT(NM_DBLCLK, &CCustomerListView::OnDblclk)
    ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, &CCustomerListView::OnColumnclick)
    ON_WM_CONTEXTMENU()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
```
Handler pattern: *read selection → UI-state permission check only → try { business-service call } catch → update document/view → post status text*. Business rules never live in the handler (except the documented smells).

### A.3 Dialog data exchange

`DoDataExchange` with `//{{AFX_DATA_MAP` markers: `DDX_Control` for controls needing methods, `DDX_Text` for values, `DDV_MaxChars`; money is edited as `CString` and converted with the money helper in `OnOK` (never DDX a `double` for currency). `OnInitDialog` loads combos from reference services (`SetItemData`), sets text limits, returns `FALSE` when focus is set manually. `OnOK` order: `UpdateData(TRUE)` → build entity → business-service call in try/catch → on failure keep the dialog open and focus the field → on success `CDialog::OnOK()`.

### A.4 Document/View

`CCustomerDoc` owns `CTypedPtrArray<CObArray, CCustomer*>` (freed in `DeleteContents`), holds the criteria, `ApplyCriteria()` calls the service and `UpdateAllViews(NULL, HINT_RELOAD)`. Views override `OnUpdate(CView*, LPARAM, CObject*)` honouring the hint. `CBaseListView::OnInitialUpdate` sets extended styles (`LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES`), builds columns from a `COLUMNDEF` table and restores widths from the registry.

### A.5 Transaction scope

```text
class CTransactionScope {
public:
    CTransactionScope(CDbConnection* pConn) : m_pConn(pConn), m_bDone(FALSE) { m_pConn->BeginTrans(); }
    ~CTransactionScope() { if (!m_bDone) m_pConn->Rollback(); }
    void Commit() { m_pConn->CommitTrans(); m_bDone = TRUE; }
private: CDbConnection* m_pConn; BOOL m_bDone;
};
```
Used for every multi-step mutation (confirm/allocate, ship, invoice, receive, payment allocation, stock transfer, EDI import). Wraps `CDatabase::BeginTrans/CommitTrans/Rollback`; the Jet profile uses the same calls (Jet supports transactions through ODBC).

### A.6 Worker thread

```text
struct SReportJob { HWND hWndNotify; int nReportId; CString strParams; BOOL* pbCancel; /* heap-allocated; freed by the receiver of WM_MDMS_REPORT_DONE */ };
UINT ReportThreadProc(LPVOID pParam)   // global function; opens its OWN CDbConnection; never touches CWnd objects
{ ... ::PostMessage(p->hWndNotify, WM_MDMS_PROGRESS, step, pct); ... ::PostMessage(p->hWndNotify, WM_MDMS_REPORT_DONE, rc, (LPARAM)pResultTable); return 0; }
```

### A.7 `.mqr` quote-request and `.mpb` price-book files

```text
.mqr (text, one record per line, fields '|'-separated, free text quoted)
MQR|1|<SalesRepCode>|<CustomerCode>|<CreatedAt>
LINE|<SKU>|<Qty>|<UoM>|<QuotedPrice>|<Note>
END|<lineCount>|<checksum>
.mpb  = CArchive of: schema version (WORD 2), generated-at (CTime), price-list id/name, N x CProduct-lite (DECLARE_SERIAL), N x price rows.
```
The reader validates header, line count and checksum and throws `CValidationException` on mismatch. The client's *File → Import quote request* turns an `.mqr` into a draft order.

### A.8 NT service skeleton

`main`/`WinMain` → parse `/install`, `/remove`, `/console`; otherwise `StartServiceCtrlDispatcher` with a `SERVICE_TABLE_ENTRY`; `ServiceMain` registers the control handler, reports `SERVICE_START_PENDING` → `SERVICE_RUNNING`; a worker thread runs the job loop until a stop `CEvent` is signalled; `SERVICE_CONTROL_STOP/SHUTDOWN` sets the event and reports `SERVICE_STOP_PENDING` → `SERVICE_STOPPED`. `AfxWinInit` is called once at start so MFC collections, `CDatabase` and `CString` work in the service.

---

## Appendix B — README.md template (the agent must produce a real one)

1 What this is (synthetic 2001-era MFC application; not for production) · 2 Technology and architecture at a glance (copy of §3.1 summary and §4.1 diagram) · 3 Workspace contents (8 projects) · 4 Prerequisites (authentic: VC++ 6.0 SP5, Platform SDK, MDAC 2.6, SQL Server 2000 or Jet; compatibility: VS 2022 with the MFC component) · 5 Quick start (`scripts\build.bat`, `scripts\run-app.bat`, demo logins) · 6 Database profiles (Jet vs. SQL Server, `MdmsAdmin` setup, DSN) · 7 Running tests · 8 Project structure · 9 Feature tour (module → screen) · 10 Configuration reference (INI/registry) · 11 Scheduler service and EDI samples · 12 Generating reports and catalogs · 13 Troubleshooting (MFC missing, ODBC DSN, Jet file share, service rights, DPI/visual styles) · 14 Known limitations · 15 Synthetic-data notice.

## Appendix C — Self-check checklist for the agent before finishing

1. Did I run the verifier after the last edit? 2. Do the report metrics come from scripts run on the final tree? 3. Did I state exactly which verification levels (L0–L4) were reached and which toolset was used? 4. Does every control referenced in code exist in its `.rc` template? 5. Any forbidden word (TODO/stub/placeholder) or post-2001 construct in source? 6. Does every document, README and report say the app is **Meridian DMS (wholesale distribution)**, 2001 stack, with no banking content left? 7. Is the delivery report honest about anything not compiled or run? 8. Did I avoid starting React/REST work?

**Final instruction:** prioritise a coherent, compilable, internally consistent and analysable 2001-era MFC application over merely hitting a line count. The ≈15,000-LOC target should emerge from real modules, reusable UI, business services, data access, reporting, administration, the scheduler and tests — never from padding.
