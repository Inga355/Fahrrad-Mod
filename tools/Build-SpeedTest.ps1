param([Parameter(Mandatory)][string]$GameRoot)
$ErrorActionPreference = 'Stop'
$media = Join-Path $GameRoot 'media_soviet'
$draft = "$media/workshop_wip/3853762162"
$owner = @(Get-Content "$draft/workshopconfig.ini" | Where-Object { $_ -match '^\$OWNER_ID\s+\d+\s*$' })
if ($owner.Count -ne 1) { throw 'Expected one local draft owner.' }
$out = Join-Path $PSScriptRoot '../out'
foreach ($id in '1900120122','1900120123') {
    foreach ($path in "$out/$id","$media/workshop_wip/$id","$GameRoot/../../workshop/content/784150/$id") {
        if (Test-Path -LiteralPath $path) { throw "Already exists: $path" }
    }
}
$script = "$out/1900120122"
$vehicle = "$out/1900120123"
$folder = 'test_bicycle_0kw_30'
$base = "$draft/test_bicycle_0kw_22"
$definition = Get-Content "$base/script.ini" -Raw
if ($definition -notmatch '(?m)^\$MOVEMENT_SPEED 22\r?$' -or $definition -notmatch '(?m)^\$MOVEMENT_POWER_KW 0\r?$') {
    throw 'Expected the registered 22 km/h bicycle.'
}
New-Item -ItemType Directory -Path "$script/include",$vehicle | Out-Null
Copy-Item "$media/scripts/SOVIETInstructions.txt" "$script/include"
Copy-Item "$PSScriptRoot/../mod/speed/BicycleSpeed.txt" $script
Copy-Item "$draft/previewimage.png" "$script/BicycleSpeed.png"
Copy-Item $base "$vehicle/$folder" -Recurse
$definition.Replace('$MOVEMENT_SPEED 22','$MOVEMENT_SPEED 30').Replace('22 km/h','30 km/h') |
    Set-Content "$vehicle/$folder/script.ini" -Encoding ascii -NoNewline
foreach ($dir in $vehicle,$script) {
    Copy-Item "$draft/previewimage.png" $dir
    $type,$object = if ($dir -eq $script) {
        'SCRIPT','$OBJECT_SCRIPT BicycleSpeed "Bicycle speed measurement"'
    } else {
        'VEHICLE','$OBJECT_VEHICLE test_bicycle_0kw_30'
    }
    @('$ITEM_ID ' + (Split-Path $dir -Leaf)
      $owner[0]
      '$ITEM_TYPE WORKSHOP_ITEMTYPE_' + $type
      '$VISIBILITY 2'
      '$ITEM_NAME "Bicycle speed test ' + $type + '"'
      '$ITEM_DESC "Local experiment. Never publish."'
      $object
      '$END') | Set-Content "$dir/workshopconfig.ini" -Encoding ascii
}
