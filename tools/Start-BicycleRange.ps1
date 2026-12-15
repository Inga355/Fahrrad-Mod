param([ValidateRange(0,1800)][int]$Seconds = 0, [switch]$PausedShopping)
$ErrorActionPreference = 'Stop'
$games = @(Get-Process -Name SOVIET64 -ErrorAction SilentlyContinue)
if ($games.Count -ne 1) { throw 'Start exactly one SOVIET64 game and load a disposable save.' }
$exe = Join-Path $PSScriptRoot '..\out\ParkingProbe.exe'
if (!(Test-Path -LiteralPath $exe)) { throw 'Build ParkingProbe first. See README.md.' }
Push-Location (Join-Path $PSScriptRoot '..')
try {
    $mode = if ($PausedShopping) { '--catalog' } else { '--unified' }
    if ($PausedShopping -and $Seconds -eq 0) { $Seconds = 1800 }
    & $exe $games[0].Id $Seconds $mode
    if ($LASTEXITCODE -ne 0) { throw "Filter stopped with exit code $LASTEXITCODE." }
} finally {
    Pop-Location
}
