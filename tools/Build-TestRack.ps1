[CmdletBinding()]
param([Parameter(Mandatory)][string]$GameRoot, [switch]$Dealer)
$ErrorActionPreference = 'Stop'
$media = Join-Path (Resolve-Path -LiteralPath $GameRoot).Path 'media_soviet'
$item, $folder, $donor, $number, $title = if ($Dealer) {
    '1900120121', 'soviet_bicycle_dealer', 'cardealer', '2043', 'Test Bicycle Dealer'
} else {
    '1900120120', 'soviet_bicycle_rack', 'parking_small', '6017', 'Test Bicycle Rack'
}
$root = Join-Path $PSScriptRoot "../out/$item"
$building = Join-Path $root $folder
if (Test-Path -LiteralPath $root) { throw "Move existing $root aside first." }
$source = Get-Content -Raw -LiteralPath "$media/buildings_types/$donor.ini"
$type = if ($Dealer) { '$TYPE_CAR_DEALER' } else { '$TYPE_PARKING' }
if ($source -notmatch ('(?m)^\$NAME ' + $number + '\r?$') -or !$source.Contains($type)) {
    throw 'Unexpected stock building definition.'
}
# Keep ownership local. This synthetic item number must never be published.
$owner = @(Get-Content "$media/workshop_wip/3853762162/workshopconfig.ini" |
    Where-Object { $_ -match '^\$OWNER_ID\s+\d+\s*$' })
if ($owner.Count -ne 1) { throw 'Expected one owner in the local bicycle draft.' }
New-Item -ItemType Directory -Path $building | Out-Null
Copy-Item "$media/buildings/$donor.nmf" "$building/model.nmf"
$material = if ($Dealer) { 'cardealer' } else { 'parking' }
Copy-Item "$media/buildings/$material.mtl" "$building/material.mtl"
$emissive = ''
if ($Dealer) {
    Copy-Item "$media/buildings/cardealer_e.mtl" "$building/emissive.mtl"
    $emissive = " MATERIALEMISSIVE emissive.mtl`r`n"
}
foreach ($ext in 'bbox','fire') {
    Copy-Item "$media/buildings_types/$donor.$ext" "$building/building.$ext"
}
Copy-Item "$media/editor/tool_$donor.png" "$building/imagegui.png"
Copy-Item "$building/imagegui.png" "$root/previewimage.png"
$source.Replace(('$NAME ' + $number), ('$NAME_STR "' + $title + '"')) |
    Set-Content "$building/building.ini" -Encoding ASCII
@"
`$TYPE_WORKSHOP
 MODEL model.nmf
 MATERIAL material.mtl
${emissive} LIFE 3800.000000
 EXPLOSION_GROUP 0
 DERBIS_FALLING_FX buildingfall1 1.000000
 DERBIS_FALLED_FX buildingfall2 0.900000
 DERBIS_FALLED_SFX collapse
 DERBIS_NUM 1
 DERBIS_FALLING_FX_MAXTIME 1.200000
 DERBIS_SCALE 0.500000
 DERBIS_MESH buildings/buildingwreck1.nmf buildings/buildingwreck.mtl
 END
"@ | Set-Content "$building/renderconfig.ini" -Encoding ASCII
$itemName = if ($Dealer) { $title } else { 'Soviet Bicycle Rack Test' }
$purpose = if ($Dealer) { 'vehicle' } else { 'parking' }
@(('$ITEM_ID ' + $item), $owner[0], '$ITEM_TYPE WORKSHOP_ITEMTYPE_BUILDING',
  '$VISIBILITY 2', ('$ITEM_NAME "' + $itemName + '"'),
  ('$ITEM_DESC "Local ' + $purpose + ' experiment. Never upload this placeholder."'),
  ('$OBJECT_BUILDING ' + $folder), '$END') |
    Set-Content "$root/workshopconfig.ini" -Encoding ASCII
