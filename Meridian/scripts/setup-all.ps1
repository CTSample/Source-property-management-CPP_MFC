# setup-all.ps1 : one-step setup  =  create database  ->  build  ->  run unit tests.
#
# Run from a PowerShell window opened in the Meridian folder:
#     powershell -ExecutionPolicy Bypass -File scripts\setup-all.ps1
# Add -NoPause when running it from another script.
param([switch]$NoPause)

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$here = Join-Path $root 'scripts'
$ps   = (Get-Process -Id $PID).Path
$steps = @()

function Step([string]$title, [string]$script, [string[]]$extra) {
    Write-Host ""
    Write-Host "=== $title ===" -ForegroundColor Cyan
    # Out-Host: show the child's messages live and keep them out of this function's return value.
    & $ps -NoProfile -ExecutionPolicy Bypass -File (Join-Path $here $script) @extra 2>&1 | Out-Host
    $rc = [int]$LASTEXITCODE
    $script:steps += [pscustomobject]@{ Step = $title; Result = $(if ($rc -eq 0) { 'OK' } else { "FAILED ($rc)" }) }
    return $rc
}

Write-Host "Meridian DMS - setup" -ForegroundColor Cyan
$rc = Step '1/3 Create demo database' 'create-database.ps1' @('-Force')
if ($rc -eq 0) { $rc = Step '2/3 Build (Debug, Win32)' 'build.ps1' @('-Configuration', 'Debug') }
if ($rc -eq 0) { $rc = Step '3/3 Run unit tests' 'run-tests.ps1' @('-Configuration', 'Debug') }
if ($rc -eq 0) {
    Write-Host ""
    Write-Host "Start the application with:  powershell -ExecutionPolicy Bypass -File scripts\\run-app.ps1   (sign in: admin / Demo#2001)" -ForegroundColor Green
}

Write-Host ""
Write-Host "=== Summary ===" -ForegroundColor Cyan
$steps | Format-Table -AutoSize | Out-String | Write-Host
if ($rc -ne 0) {
    Write-Host "Setup stopped at the first failed step. See docs\GETTING-STARTED.md > Troubleshooting." -ForegroundColor Yellow
}
if (-not $NoPause) { Read-Host "Press Enter to close" | Out-Null }
exit $rc
