# install-tools.ps1 : installs the C++ compiler + MFC needed to build Meridian DMS (one time).
#
# Installs "Visual Studio 2022 Build Tools" (command-line compiler, no editor; about 4-6 GB) with:
#   - Desktop development with C++
#   - C++ MFC for latest v143 build tools (x86 & x64)
#
# Needs: Windows 10/11, internet, and an ADMINISTRATOR PowerShell window (right-click PowerShell > Run as administrator).
# Usage:  powershell -ExecutionPolicy Bypass -File scripts\install-tools.ps1
# Add -FullIde to install Visual Studio 2022 Community (with the editor) instead of the Build Tools.
param([switch]$FullIde)

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdmin) {
    Write-Host "ERROR: this script must run as Administrator." -ForegroundColor Red
    Write-Host "Close this window. Click Start, type PowerShell, right-click 'Windows PowerShell' > Run as administrator,"
    Write-Host "then 'cd' to the Meridian folder and run the command again."
    exit 1
}

$winget = Get-Command winget -ErrorAction SilentlyContinue
if (-not $winget) {
    Write-Host "winget was not found on this PC." -ForegroundColor Yellow
    Write-Host "Install it from the Microsoft Store ('App Installer'), or install by hand:"
    Write-Host "  https://visualstudio.microsoft.com/downloads/  > 'Build Tools for Visual Studio 2022' (or Community)"
    Write-Host "  tick 'Desktop development with C++' and, under Individual components,"
    Write-Host "  'C++ MFC for latest v143 build tools (x86 & x64)'."
    exit 2
}

$id = 'Microsoft.VisualStudio.2022.BuildTools'
if ($FullIde) { $id = 'Microsoft.VisualStudio.2022.Community' }
# Workload ids differ: Build Tools = VCTools ("C++ build tools"); full IDE = NativeDesktop ("Desktop development with C++").
$workload = 'Microsoft.VisualStudio.Workload.VCTools'
if ($FullIde) { $workload = 'Microsoft.VisualStudio.Workload.NativeDesktop' }
$override = "--passive --norestart --wait --add $workload --add Microsoft.VisualStudio.Component.VC.ATLMFC --includeRecommended"

Write-Host "Installing $id (this downloads several GB and can take 10-30 minutes) ..." -ForegroundColor Cyan
winget install --id $id --exact --accept-package-agreements --accept-source-agreements --override $override
$rc = $LASTEXITCODE

# 3010 = success, restart suggested
if ($rc -ne 0 -and $rc -ne 3010) {
    Write-Host ""
    Write-Host "Installation returned code $rc." -ForegroundColor Red
    Write-Host "If a Visual Studio installer window is open, finish it there. Otherwise send this output to the developer."
    exit $rc
}

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (Test-Path $vswhere) {
    $ms = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.ATLMFC -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
    if ($ms) {
        Write-Host ""
        Write-Host "Installed. MSBuild with MFC found: $ms" -ForegroundColor Green
        Write-Host "Now run:  powershell -ExecutionPolicy Bypass -File scripts\setup-all.ps1"
        exit 0
    }
}
Write-Host ""
Write-Host "The installer finished, but the MFC component was not detected." -ForegroundColor Yellow
Write-Host "Open 'Visual Studio Installer' > Modify > Individual components > tick 'C++ MFC for latest v143 build tools (x86 & x64)'."
exit 3
