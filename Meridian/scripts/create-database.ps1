# create-database.ps1 : creates data\meridian.mdb (Jet 4.0) from database\jet\*.sql
#
# The Jet 4.0 OLE DB provider is 32-bit only, so this script relaunches itself in 32-bit PowerShell
# when it was started in 64-bit PowerShell.
#
param(
    [string]$Root = (Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)),
    [switch]$Force
)

$ErrorActionPreference = 'Stop'

if ([IntPtr]::Size -ne 4) {
    $ps32 = Join-Path $env:SystemRoot 'SysWOW64\WindowsPowerShell\v1.0\powershell.exe'
    if (-not (Test-Path $ps32)) {
        Write-Host "ERROR: 32-bit PowerShell not found at $ps32" -ForegroundColor Red
        exit 2
    }
    $argList = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', $MyInvocation.MyCommand.Path, '-Root', $Root)
    if ($Force) { $argList += '-Force' }
    & $ps32 @argList | Out-Host
    exit ([int]$LASTEXITCODE)
}

$dataDir = Join-Path $Root 'data'
$mdb     = Join-Path $dataDir 'meridian.mdb'
$sqlDir  = Join-Path $Root 'database\jet'

if (-not (Test-Path $dataDir)) { New-Item -ItemType Directory -Path $dataDir | Out-Null }
if (Test-Path $mdb) {
    if (-not $Force) {
        Write-Host "data\meridian.mdb already exists. Use -Force to recreate it (all data is lost)." -ForegroundColor Yellow
        exit 0
    }
    Remove-Item $mdb -Force
}

# The Jet SQL files hold one statement per ';'-terminated block; '--' lines are comments (Jet has no comment syntax).
function Get-Statements([string]$path) {
    $list = New-Object System.Collections.ArrayList
    $buf = ''
    foreach ($line in [System.IO.File]::ReadAllLines($path)) {
        $t = $line.Trim()
        if ($t.Length -eq 0 -or $t.StartsWith('--')) { continue }
        if ($buf.Length -gt 0) { $buf = $buf + ' ' + $t } else { $buf = $t }
        if ($t.EndsWith(';')) {
            [void]$list.Add($buf.Substring(0, $buf.Length - 1))
            $buf = ''
        }
    }
    if ($buf.Length -gt 0) { throw "Unterminated statement at end of $path : $buf" }
    return ,$list
}

Write-Host "Creating $mdb ..."
try {
    $cat = New-Object -ComObject ADOX.Catalog
    $cat.Create("Provider=Microsoft.Jet.OLEDB.4.0;Data Source=$mdb;Jet OLEDB:Engine Type=5")
    [void][System.Runtime.InteropServices.Marshal]::ReleaseComObject($cat)
} catch {
    Write-Host "ERROR: cannot create a Jet database: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "The Microsoft Jet 4.0 OLE DB provider is part of Windows (32-bit). If it is missing, install the 'Microsoft Access Database Engine' redistributable (32-bit)."
    exit 3
}

$conn = New-Object -ComObject ADODB.Connection
$conn.Open("Provider=Microsoft.Jet.OLEDB.4.0;Data Source=$mdb")

$failed = 0
function Run-File([string]$name, [bool]$required) {
    $path = Join-Path $sqlDir $name
    $stmts = Get-Statements $path
    $ok = 0
    $bad = 0
    foreach ($s in $stmts) {
        try {
            $conn.Execute($s) | Out-Null
            $ok++
        } catch {
            $bad++
            $short = $s
            if ($short.Length -gt 140) { $short = $short.Substring(0, 140) + '...' }
            Write-Host "  FAILED: $short" -ForegroundColor Red
            Write-Host "          $($_.Exception.Message)" -ForegroundColor Red
        }
    }
    $color = 'Green'
    if ($bad -gt 0) { $color = 'Red' }
    Write-Host ("  {0,-16} {1} ok, {2} failed" -f $name, $ok, $bad) -ForegroundColor $color
    return $bad
}

$failed += Run-File 'schema.sql'  $true
$failed += Run-File 'indexes.sql' $true
$failed += Run-File 'seed.sql'    $true
# CHECK constraints last: they are valid only through ADO/OLE DB (not ODBC), which is what this script uses.
$failed += Run-File 'checks-ado.sql' $false

# Sanity report
function Count([string]$table) {
    $rs = $conn.Execute("SELECT COUNT(*) FROM $table")
    $n = $rs.Fields.Item(0).Value
    $rs.Close()
    return $n
}
Write-Host ""
Write-Host "Row counts:"
foreach ($t in 'WAREHOUSE','CUSTOMER','PRODUCT','STOCK_LEVEL','APP_USER','APP_ROLE','ROLE_PERMISSION') {
    try { Write-Host ("  {0,-16} {1}" -f $t, (Count $t)) } catch { Write-Host "  $t : $($_.Exception.Message)" -ForegroundColor Red; $failed++ }
}
try {
    $rs = $conn.Execute("SELECT PasswordSalt, PasswordHash FROM APP_USER WHERE UserName = 'admin'")
    $salt = $rs.Fields.Item(0).Value
    $hash = $rs.Fields.Item(1).Value
    $rs.Close()
    $md5 = [System.Security.Cryptography.MD5]::Create()
    $bytes = $md5.ComputeHash([System.Text.Encoding]::ASCII.GetBytes($salt + 'Demo#2001'))
    $calc = ([BitConverter]::ToString($bytes) -replace '-', '').ToLower()
    if ($calc -eq $hash) { Write-Host "Admin password hash check: OK" -ForegroundColor Green }
    else { Write-Host "Admin password hash check: MISMATCH" -ForegroundColor Red; $failed++ }
} catch {
    Write-Host "Admin hash check could not run: $($_.Exception.Message)" -ForegroundColor Red
    $failed++
}
$conn.Close()

if ($failed -gt 0) {
    Write-Host ""
    Write-Host "$failed problem(s). The database file exists but is incomplete. Send the red lines above to the developer." -ForegroundColor Red
    exit 1
}
Write-Host ""
Write-Host "Database ready: $mdb" -ForegroundColor Green
exit 0
