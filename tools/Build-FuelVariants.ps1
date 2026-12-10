[CmdletBinding()]
param(
    [ValidateSet('NoConsumptionEntry', 'LowPower', 'ZeroPower', 'ZeroPower22', 'ZeroPower25')]
    [string[]]$Include = @('NoConsumptionEntry', 'LowPower', 'ZeroPower')
)

$ErrorActionPreference = 'Stop'
$output = Join-Path (Split-Path -Parent $PSScriptRoot) 'out'
$baseline = Join-Path $output 'test_bicycle'
$definition = Get-Content -LiteralPath (Join-Path $baseline 'script.ini') -Raw
$powerPattern = '(?m)^\$MOVEMENT_POWER_KW 17(?=\r?$)'
$speedPattern = '(?m)^\$MOVEMENT_SPEED 18(?=\r?$)'
$variants = @(
    @{
        Id = 'NoConsumptionEntry'
        Folder = 'test_bicycle_no_consumption_entry'
        Name = 'Test Bicycle No Consumption Entry'
        Pattern = '(?m)^\$MOVEMENT_CONSPUMPTION 0\r?\n'
        Replacement = ''
    }
    @{
        Id = 'LowPower'
        Folder = 'test_bicycle_1kw'
        Name = 'Test Bicycle 1 kW'
        Pattern = $powerPattern
        Replacement = '$MOVEMENT_POWER_KW 1'
    }
    @{
        Id = 'ZeroPower'
        Folder = 'test_bicycle_0kw'
        Name = 'Test Bicycle 0 kW'
        Pattern = $powerPattern
        Replacement = '$MOVEMENT_POWER_KW 0'
    }
    @{
        Id = 'ZeroPower22'
        Folder = 'test_bicycle_0kw_22'
        Name = 'Test Bicycle 0 kW 22 km/h'
        Pattern = $powerPattern
        Replacement = '$MOVEMENT_POWER_KW 0'
        Speed = 22
    }
    @{
        Id = 'ZeroPower25'
        Folder = 'test_bicycle_0kw_25'
        Name = 'Test Bicycle 0 kW 25 km/h'
        Pattern = $powerPattern
        Replacement = '$MOVEMENT_POWER_KW 0'
        Speed = 25
    }
) | Where-Object { $_.Id -in $Include }

foreach ($variant in $variants) {
    $target = Join-Path $output $variant.Folder
    if (Test-Path -LiteralPath $target) {
        throw "Output already exists at $target. Move it aside before rebuilding."
    }
    if ([regex]::Matches($definition, $variant.Pattern).Count -ne 1) {
        throw "Unexpected baseline definition for $($variant.Name)."
    }
    if ($variant.ContainsKey('Speed') -and [regex]::Matches($definition, $speedPattern).Count -ne 1) {
        throw "Unexpected baseline speed for $($variant.Name)."
    }
}

foreach ($variant in $variants) {
    $target = Join-Path $output $variant.Folder
    Copy-Item -LiteralPath $baseline -Destination $target -Recurse
    $script = [regex]::Replace($definition, $variant.Pattern, $variant.Replacement)
    if ($variant.ContainsKey('Speed')) {
        $script = [regex]::Replace($script, $speedPattern, ('$MOVEMENT_SPEED ' + $variant.Speed))
    }
    $script.Replace('$NAME_STR "Test Bicycle"', ('$NAME_STR "' + $variant.Name + '"')) |
        Set-Content -LiteralPath (Join-Path $target 'script.ini') -Encoding ascii -NoNewline
    Write-Output "Built test variant: $target"
}
