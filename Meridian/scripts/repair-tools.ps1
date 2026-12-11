# repair-tools.ps1 : adds the C++ compiler + MFC to a Visual Studio / Build Tools install that lacks them.
#
# Use this when build.ps1 reports that the C++ build files are missing.
# Run in an ADMINISTRATOR PowerShell window:
#     powershell -ExecutionPolicy Bypass -File scripts\repair-tools.ps1
#
# It downloads Microsoft's official installer (vs_BuildTools.exe, about 4 MB) and runs it against the existing
# Build Tools folder with the C++ workload + MFC.  (Calling the installed setup.exe directly returned exit code 87.)

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdmin) {
    Write-Host "ERROR: run this in an Administrator PowerShell (Start > PowerShell > right-click > Run as administrator)." -ForegroundColor Red
    exit 1
}

$installPath = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\2022\BuildTools'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (Test-Path $vswhere) {
    $found = & $vswhere -latest -products '*' -property installationPath | Select-Object -First 1
    if ($found) { $installPath = $found }
}
Write-Host "Target install folder: $installPath"
$props = Join-Path $installPath 'MSBuild\Microsoft\VC\v170\Microsoft.Cpp.Default.props'
if (Test-Path $props) {
    Write-Host "C++ build files are already present. Nothing to do." -ForegroundColor Green
    exit 0
}

# Download the official bootstrapper.
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
$boot = Join-Path $env:TEMP 'vs_BuildTools.exe'
Write-Host "Downloading the Visual Studio Build Tools installer ..." -ForegroundColor Cyan
try {
    Invoke-WebRequest -Uri 'https://aka.ms/vs/17/release/vs_BuildTools.exe' -OutFile $boot -UseBasicParsing
} catch {
    Write-Host "ERROR: download failed: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "Download it by hand from https://aka.ms/vs/17/release/vs_BuildTools.exe and run:"
    Write-Host "  vs_BuildTools.exe --installPath `"$installPath`" --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.ATLMFC --includeRecommended --passive --norestart"
    exit 5
}

$argText = "--installPath `"$installPath`" --add Microsoft.VisualStudio.Workload.VCTools " +
           "--add Microsoft.VisualStudio.Component.VC.ATLMFC --includeRecommended --passive --norestart --wait"
Write-Host "Adding the C++ tools and MFC (several GB, 10-30 minutes). A progress window will appear ..." -ForegroundColor Cyan
$p = Start-Process -FilePath $boot -ArgumentList $argText -Wait -PassThru
Write-Host "Installer exit code: $($p.ExitCode)"

if (Test-Path $props) {
    Write-Host "C++ build files are now present." -ForegroundColor Green
    Write-Host "Now run:  powershell -ExecutionPolicy Bypass -File scripts\setup-all.ps1"
    exit 0
}
Write-Host "The C++ build files are still missing ($props)." -ForegroundColor Red
Write-Host "Exit code 3010 means success but a restart is needed; restart Windows and run setup-all.ps1."
Write-Host "Otherwise install by hand: Start > 'Visual Studio Installer' > Modify on 'Build Tools 2022' >"
Write-Host "  tick the workload 'Desktop development with C++' (or 'C++ build tools'), then Individual components >"
Write-Host "  tick 'C++ MFC for latest v143 build tools (x86 & x64)' > Modify."
Write-Host "If it still fails, send the newest log files from %TEMP% named dd_*.log (sort by date) to the developer."
exit 4
