$ErrorActionPreference = 'Stop'

$msysRoot = if ($env:SEED_MSYS2_ROOT) { $env:SEED_MSYS2_ROOT } else { 'C:\msys64' }
$bash = Join-Path $msysRoot 'usr\bin\bash.exe'
if (!(Test-Path -LiteralPath $bash -PathType Leaf)) {
    throw 'Install MSYS2 or set SEED_MSYS2_ROOT. See ENVIRONMENT.md.'
}

Push-Location $PSScriptRoot
try {
    & $bash -c 'export PATH="/ucrt64/bin:/usr/bin:$PATH"; exec make "$@"' seed-make @args
    $makeExitCode = $LASTEXITCODE
} finally {
    Pop-Location
}
exit $makeExitCode
