# run-app.ps1 : starts the Meridian DMS client (MeridianDMS.exe) built by scripts\build.ps1.
#
# Usage:  powershell -ExecutionPolicy Bypass -File scripts\run-app.ps1 [-Configuration Debug|Release]
# Sign in as admin / Demo#2001 (other demo accounts are listed on the sign-in dialog).
param([ValidateSet('Debug', 'Release')][string]$Configuration = 'Debug')

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$bin  = Join-Path $root "compat\vs2022\bin\$Configuration"
$exe  = Join-Path $bin 'MeridianDMS.exe'
$mdb  = Join-Path $root 'data\meridian.mdb'

if (-not (Test-Path $exe)) {
    Write-Host "ERROR: $exe not found. Run scripts\build.ps1 first." -ForegroundColor Red
    exit 20
}
if (-not (Test-Path $mdb)) {
    Write-Host "The demo database is missing; creating it ..." -ForegroundColor Yellow
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $root 'scripts\create-database.ps1') | Out-Host
}
# Jet ODBC is 32-bit: the client is built as Win32, so it can open the .mdb directly.
Write-Host "Starting $exe"
Start-Process -FilePath $exe -WorkingDirectory $bin
exit 0
