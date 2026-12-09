[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $GameRoot
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$media = Join-Path (Resolve-Path -LiteralPath $GameRoot).Path 'media_soviet'
$donor = Join-Path $media 'vehicles/personal_f126'
$output = Join-Path $projectRoot 'out/test_bicycle'
$vehicleFiles = @('main.nmf', 'bbox.bin', 'material.mtl', 'diffuse.dds',
    'preview.dds', 'preview_side.dds')

if (Test-Path -LiteralPath $output) {
    throw "Output already exists at $output. Move it aside before rebuilding."
}

foreach ($file in $vehicleFiles) {
    if (!(Test-Path -LiteralPath (Join-Path $donor $file) -PathType Leaf)) {
        throw "Missing donor file: $file"
    }
}

$material = Get-Content -LiteralPath (Join-Path $donor 'material.mtl') -Raw
$donorTexture = '$TEXTURE 0 vehicles/personal_f126/diffuse.dds'
if (!$material.Contains($donorTexture)) {
    throw 'The donor material layout changed. Review the installed assets before rebuilding.'
}

New-Item -ItemType Directory -Path $output | Out-Null
foreach ($file in $vehicleFiles | Where-Object { $_ -ne 'material.mtl' }) {
    Copy-Item -LiteralPath (Join-Path $donor $file) -Destination $output
}
$material.Replace($donorTexture, '$TEXTURE_MTL 0 diffuse.dds') |
    Set-Content -LiteralPath (Join-Path $output 'material.mtl') -Encoding ascii
Copy-Item -LiteralPath (Join-Path $projectRoot 'mod/script.ini') -Destination $output
Write-Output "Built local vehicle payload: $output"
