# run-tests.ps1 : runs MdmsTests.exe built by scripts\build.ps1 and saves the output to docs\test-results.txt
#
# Usage:  powershell -ExecutionPolicy Bypass -File scripts\run-tests.ps1 [-Configuration Debug|Release] [-Group Crypto]
param(
    [ValidateSet('Debug', 'Release')][string]$Configuration = 'Debug',
    [string]$Group = ''
)

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$bin  = Join-Path $root "compat\vs2022\bin\$Configuration"
$exe  = Join-Path $bin 'MdmsTests.exe'
$out  = Join-Path $root 'docs\test-results.txt'

if (-not (Test-Path $exe)) {
    Write-Host "ERROR: $exe not found. Run scripts\build.ps1 -Configuration $Configuration first." -ForegroundColor Red
    exit 20
}

Push-Location $bin
try {
    if ($Group -ne '') { $text = & $exe $Group 2>&1 } else { $text = & $exe 2>&1 }
    $rc = $LASTEXITCODE
} finally {
    Pop-Location
}
$text | Out-File -FilePath $out -Encoding ascii
$text | ForEach-Object { Write-Host $_ }
Write-Host ""
if ($rc -eq 0) {
    Write-Host "ALL TESTS PASSED" -ForegroundColor Green
} else {
    Write-Host "TESTS FAILED or the program crashed (exit code $rc). Output saved in docs\test-results.txt" -ForegroundColor Red
}
exit $rc
