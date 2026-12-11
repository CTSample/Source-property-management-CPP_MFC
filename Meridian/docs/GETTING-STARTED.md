# Getting started: build and run Meridian DMS

This guide assumes nothing. Follow the steps in order. **Nothing here has been run by the author yet**, because the
sandbox that generated the code has no Windows or Visual Studio. The first build on your PC is therefore the first
real compile, and compiler errors are likely. The scripts save the errors to a file so you can send them back.

## What you can run today

| Thing | Status |
|---|---|
| Demo database (`data\meridian.mdb`) | Script ready: creates 54 tables and demo data |
| Unit tests (`MdmsTests.exe`, 63 tests) | Source ready; first build will show if it compiles |
| The Meridian application window (`MeridianDMS.exe`) | Source written (sign-in, dashboard, 7 list screens); **never compiled yet**, so the first build may show compiler errors |

After a successful build, start the application with `powershell -ExecutionPolicy Bypass -File scripts\run-app.ps1` and sign in as `admin` / `Demo#2001`. You get a sign-in dialog, then a dashboard with live counts from the database, and list screens under the Navigate menu (customers, products, stock, warehouses, users, audit log, login history). Double-click a customer or product row for its details.

## 1. One-time installation

**Easiest:** open PowerShell **as Administrator** (Start > type PowerShell > right-click > Run as administrator), `cd` to the
Meridian folder and run `powershell -ExecutionPolicy Bypass -File scripts\install-tools.ps1`. It installs the Visual Studio 2022
Build Tools with MFC (no editor, several GB, 10-30 minutes). Add `-FullIde` if you also want the Visual Studio editor.
Then continue with step 2. Or install by hand:

You need a Windows PC (Windows 10 or 11) and Visual Studio:

1. Download **Visual Studio 2022 Community** (free): https://visualstudio.microsoft.com/downloads/
2. In the installer, tick the workload **Desktop development with C++**.
3. Open the **Individual components** tab and tick **C++ MFC for latest v143 build tools (x86 & x64)**.
   (This is easy to miss. Without it the build stops with "afxwin.h not found".)
4. Click Install and wait.

Already have Visual Studio? Open **Visual Studio Installer > Modify** and check the same two items.
A different version (2019) works too: add `-Toolset v142` to the build command in step 3.

## 2. Open a PowerShell window in the project folder

1. Open File Explorer and go to the `Meridian` folder (the one containing `Meridian.dsw` and `scripts`).
2. Click the address bar, type `powershell`, press Enter.

## 3. Option A: do everything in one step

```
powershell -ExecutionPolicy Bypass -File scripts\setup-all.ps1
```

It runs three steps and prints a summary table: create database, build, run tests.
If a step fails it stops there. Use Option B to repeat a single step.

## 3. Option B: step by step

```
powershell -ExecutionPolicy Bypass -File scripts\create-database.ps1
powershell -ExecutionPolicy Bypass -File scripts\build.ps1
powershell -ExecutionPolicy Bypass -File scripts\run-tests.ps1
```

* `create-database.ps1` creates `data\meridian.mdb`. Add `-Force` to delete and recreate it. It ends with
  `Admin password hash check: OK` and `Database ready`.
* `build.ps1` builds `MdmsCommon`, `MdmsData`, `MdmsBusiness` and `MdmsTests` (Debug, 32-bit). Add
  `-Configuration Release` for a release build. Output goes to `compat\vs2022\bin\Debug\`.
* `run-tests.ps1` runs the tests and saves the output to `docs\test-results.txt`. Success ends with
  `ALL TESTS PASSED`.

## 4. Or use the Visual Studio window instead

Double-click `compat\vs2022\Meridian.sln`. Choose **Debug** and **x86 (Win32)** in the toolbar. In Solution
Explorer right-click **MdmsTests > Set as Startup Project**, then press **Ctrl+F5**. Do not use *Build Solution* yet:
the other applications are empty and will fail to link.

## 5. If something fails (Troubleshooting)

| Message | What it means / what to do |
|---|---|
| `Microsoft.Cpp.Default.props was not found` or `the C++ build files are missing` | Visual Studio is installed without the C++ workload. In an Administrator PowerShell run `scripts\repair-tools.ps1`, then `scripts\setup-all.ps1`. |
| `Visual Studio is not installed (vswhere.exe not found)` | Run `scripts\install-tools.ps1` as Administrator (step 1), or install by hand. The database step does not need it; only the build does. |
| `the MFC component is missing` | Add "C++ MFC for latest v143 build tools" (step 1.3). |
| `running scripts is disabled` | Use the full command with `-ExecutionPolicy Bypass` exactly as shown. |
| `BUILD FAILED` | Open `logs\build-Debug-errors.log` and send it to the developer. Expected on a first build; the errors get fixed one batch at a time. |
| `cannot create a Jet database` | The Jet 4.0 database provider is missing. Install the 32-bit "Microsoft Access Database Engine 2016 Redistributable", or tell the developer; the SQL Server profile is the alternative. |
| `data\meridian.mdb already exists` | Fine. Add `-Force` to recreate it. |
| Tests print `FAIL` lines | Send `docs\test-results.txt` to the developer. |
| `MdmsTests.exe` closes at once or reports a missing DLL | Run it from `compat\vs2022\bin\Debug\`, where the three DLLs sit next to it. |

## 6. What the demo data contains

3 warehouses, 25 customers, 8 suppliers, 57 products with prices and stock, 8 user accounts. All fake.
Sign-in accounts for the future application: `clerk1`, `service1`, `whse1`, `purch1`, `credit1`, `salesmgr1`,
`auditor1`, `admin`, all with password `Demo#2001` (demo only, never use in production).

## 7. What comes next

Order, allocation, shipping, purchasing and invoicing services; then the main window and screens (the part you can
click through); the admin tool; the Windows service; larger demo data. See `docs\build-progress.md`.
