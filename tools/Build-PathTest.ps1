param([Parameter(Mandatory)][string]$GameRoot, [switch]$Install)
$ErrorActionPreference = 'Stop'
$id = '1900120129'
$wip = "$GameRoot/media_soviet/workshop_wip"
$source = "$wip/1900120128"
$base = "$source/bike5_micro6"
$out = "$PSScriptRoot/../out/$id"
foreach ($path in $out,"$wip/$id","$GameRoot/../../workshop/content/784150/$id") {
    if (Test-Path -LiteralPath $path) { throw "Already exists: $path" }
}
$owner = @(Get-Content "$source/workshopconfig.ini" | Where-Object { $_ -match '^\$OWNER_ID\s+\d+\s*$' })
$lines = Get-Content "$base/script.ini"
$personal = '$SKILL_PERSONAL 1'
if ($owner.Count -ne 1 -or $lines -notcontains '$NAME_STR "Bike5 Micro6 22 km/h"' -or
    $lines -notcontains $personal -or @($lines -match '^\$SKILL_').Count -ne 1) {
    throw 'Expected the isolated Micro6 donor.'
}
$variants = [ordered]@{
    P = @($personal)
    PA = @($personal, '$SKILL_AMBULANCE 1')
    AP = @('$SKILL_AMBULANCE 1', $personal)
    PF = @($personal, '$SKILL_FIRETRUCK 6')
    FP = @('$SKILL_FIRETRUCK 6', $personal)
    PC = @($personal, '$SKILL_POLICECAR 1')
    CP = @('$SKILL_POLICECAR 1', $personal)
    A = @('$SKILL_AMBULANCE 1')
}
New-Item -ItemType Directory -Path $out | Out-Null
Copy-Item "$source/previewimage.png" $out
$manifest = @('$ITEM_ID ' + $id
    $owner[0]
    '$ITEM_TYPE WORKSHOP_ITEMTYPE_VEHICLE'
    '$VISIBILITY 2'
    '$ITEM_NAME "Bicycle path permission test"'
    '$ITEM_DESC "Local experiment. Never publish."')
foreach ($key in $variants.Keys) {
    $folder = 'path_' + $key.ToLowerInvariant()
    Copy-Item $base "$out/$folder" -Recurse
    $definition = foreach ($line in $lines) {
        if ($line -eq $personal) { $variants[$key] }
        elseif ($line -like '$NAME_STR *') { '$NAME_STR "PathTest ' + $key + '"' }
        else { $line }
    }
    $definition | Set-Content "$out/$folder/script.ini" -Encoding ascii
    $manifest += '$OBJECT_VEHICLE ' + $folder
}
($manifest + '$END') | Set-Content "$out/workshopconfig.ini" -Encoding ascii
if ($Install) { Copy-Item $out "$wip/$id" -Recurse }
