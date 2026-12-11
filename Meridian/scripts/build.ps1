# build.ps1 : builds compat\vs2022\Meridian.sln (Win32) with the Visual Studio found on this PC.
#
# Usage:  powershell -ExecutionPolicy Bypass -File scripts\build.ps1 [-Configuration Debug|Release] [-Toolset v143]
#
# Build logs:  logs\build-<config>.log (full)  and  logs\build-<config>-errors.log (errors only).
# If the build fails, send logs\build-<config>-errors.log to the developer.
param(
    [ValidateSet('Debug', 'Release')][string]$Configuration = 'Debug',
    [string]$Toolset = '',
    [switch]$All      # build the whole solution; the UI/service projects are still empty scaffolds and will not link yet
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$sln  = Join-Path $root 'compat\vs2022\Meridian.sln'
$logs = Join-Path $root 'logs'
if (-not (Test-Path $logs)) { New-Item -ItemType Directory -Path $logs | Out-Null }

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) {
    Write-Host "ERROR: Visual Studio is not installed (vswhere.exe not found)." -ForegroundColor Red
    Write-Host "Install 'Visual Studio 2022 Community' (free) from https://visualstudio.microsoft.com/ and tick:"
    Write-Host "  - workload  'Desktop development with C++'"
    Write-Host "  - component 'C++ MFC for latest v143 build tools (x86 & x64)'"
    Write-Host "Then run this script again.  See docs\GETTING-STARTED.md"
    exit 10
}

$msbuild = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.ATLMFC -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) {
    Write-Host "ERROR: Visual Studio is installed, but the MFC component is missing." -ForegroundColor Red
    Write-Host "Open 'Visual Studio Installer' > Modify > Individual components, tick"
    Write-Host "  'C++ MFC for latest v143 build tools (x86 & x64)'  and click Modify."
    exit 11
}
Write-Host "Using MSBuild: $msbuild"

# MSBuild lives at <install>\MSBuild\Current\Bin\MSBuild.exe; the C++ targets at <install>\MSBuild\Microsoft\VC\v170.
$installDir = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $msbuild)))
$cppProps = Join-Path $installDir 'MSBuild\Microsoft\VC\v170\Microsoft.Cpp.Default.props'
if (-not (Test-Path $cppProps)) {
    Write-Host "ERROR: the C++ build files are missing in $installDir" -ForegroundColor Red
    Write-Host "Visual Studio is installed, but without the C++ workload."
    Write-Host "Fix: open an Administrator PowerShell and run:  powershell -ExecutionPolicy Bypass -File scripts\repair-tools.ps1"
    exit 12
}

$full = Join-Path $logs "build-$Configuration.log"
Remove-Item $full -ErrorAction SilentlyContinue
Remove-Item (Join-Path $logs "build-$Configuration-errors.log") -ErrorAction SilentlyContinue
$errs = Join-Path $logs "build-$Configuration-errors.log"

# Run MSBuild from the project root with RELATIVE paths: the real path contains spaces and '+', which
# Windows PowerShell 5.1 can mangle when it hands arguments to a native program.
# Default: the unit-test program and the client application (each pulls in MdmsCommon, MdmsData, MdmsBusiness through
# project references).  -All builds the whole solution, including the three projects that are still empty scaffolds.
$targets = @('compat\vs2022\MdmsTests.vcxproj', 'compat\vs2022\MdmsClient.vcxproj')
if ($All) { $targets = @('compat\vs2022\Meridian.sln') }
$rc = 0
Push-Location $root
try {
    foreach ($target in $targets) {
        Write-Host "Building: $target"
        $msArgs = @($target, '/m', '/nologo', '/v:minimal', "/p:Configuration=$Configuration", '/p:Platform=Win32',
                    "/flp:logfile=logs\build-$Configuration.log;verbosity=normal;append",
                    "/flp1:logfile=logs\build-$Configuration-errors.log;errorsonly;append")
        if ($Toolset -ne '') { $msArgs += "/p:PlatformToolset=$Toolset" }
        & $msbuild @msArgs
        if ($LASTEXITCODE -ne 0) { $rc = $LASTEXITCODE; break }
    }
} finally {
    Pop-Location
}
if ($rc -ne 0) {
    Write-Host ""
    Write-Host "BUILD FAILED (exit code $rc)." -ForegroundColor Red
    Write-Host "Compiler messages: $errs"
    Write-Host "Full log:          $full"
    Write-Host "Send logs\build-$Configuration-errors.log to the developer to get the errors fixed."
    exit $rc
}
Write-Host ""
Write-Host "BUILD OK. Output: $(Join-Path $root "compat\vs2022\bin\$Configuration")" -ForegroundColor Green
exit 0
