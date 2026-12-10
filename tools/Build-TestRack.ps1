[CmdletBinding()]
param([Parameter(Mandatory)][string]$GameRoot)
$ErrorActionPreference = 'Stop'
$media = Join-Path (Resolve-Path -LiteralPath $GameRoot).Path 'media_soviet'
$root = Join-Path $PSScriptRoot '../out/1900120120'
$rack = Join-Path $root 'soviet_bicycle_rack'
if (Test-Path -LiteralPath $root) { throw "Move existing $root aside first." }
$source = Get-Content -Raw -LiteralPath "$media/buildings_types/parking_small.ini"
if ($source -notmatch '(?m)^\$NAME 6017\r?$' -or !$source.Contains('$TYPE_PARKING')) {
    throw 'Unexpected stock parking definition.'
}
# Keep ownership local. This synthetic item number must never be published.
$owner = @(Get-Content "$media/workshop_wip/3853762162/workshopconfig.ini" |
    Where-Object { $_ -match '^\$OWNER_ID\s+\d+\s*$' })
if ($owner.Count -ne 1) { throw 'Expected one owner in the local bicycle draft.' }
New-Item -ItemType Directory -Path $rack | Out-Null
Copy-Item "$media/buildings/parking_small.nmf" "$rack/model.nmf"
Copy-Item "$media/buildings/parking.mtl" "$rack/material.mtl"
foreach ($ext in 'bbox','fire') {
    Copy-Item "$media/buildings_types/parking_small.$ext" "$rack/building.$ext"
}
Copy-Item "$media/editor/tool_parking_small.png" "$rack/imagegui.png"
Copy-Item "$rack/imagegui.png" "$root/previewimage.png"
$source.Replace('$NAME 6017','$NAME_STR "Test Bicycle Rack"') |
    Set-Content "$rack/building.ini" -Encoding ASCII
@'
$TYPE_WORKSHOP
 MODEL model.nmf
 MATERIAL material.mtl
 LIFE 3800.000000
 EXPLOSION_GROUP 0
 DERBIS_FALLING_FX buildingfall1 1.000000
 DERBIS_FALLED_FX buildingfall2 0.900000
 DERBIS_FALLED_SFX collapse
 DERBIS_NUM 1
 DERBIS_FALLING_FX_MAXTIME 1.200000
 DERBIS_SCALE 0.500000
 DERBIS_MESH buildings/buildingwreck1.nmf buildings/buildingwreck.mtl
 END
'@ | Set-Content "$rack/renderconfig.ini" -Encoding ASCII
@('$ITEM_ID 1900120120', $owner[0], '$ITEM_TYPE WORKSHOP_ITEMTYPE_BUILDING',
  '$VISIBILITY 2', '$ITEM_NAME "Soviet Bicycle Rack Test"',
  '$ITEM_DESC "Local parking experiment. Never upload this placeholder."',
  '$OBJECT_BUILDING soviet_bicycle_rack', '$END') |
    Set-Content "$root/workshopconfig.ini" -Encoding ASCII
