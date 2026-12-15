param([Parameter(Mandatory)][string]$GameRoot, [switch]$Install, [switch]$Fuel, [switch]$Minimum, [switch]$Scale, [switch]$Micro)
$ErrorActionPreference = 'Stop'
if (@($Fuel,$Minimum,$Scale,$Micro | Where-Object { $_ }).Count -gt 1) { throw 'Choose one experiment.' }
$id = if ($Micro) { '1900120128' } elseif ($Scale) { '1900120127' } elseif ($Minimum) { '1900120126' } elseif ($Fuel) { '1900120125' } else { '1900120124' }
$media = Join-Path $GameRoot 'media_soviet'
$draft = "$media/workshop_wip/3853762162"
$base = "$draft/test_bicycle_0kw_22"
$out = "$PSScriptRoot/../out/$id"
$destination = "$media/workshop_wip/$id"
foreach ($path in $out,$destination,"$GameRoot/../../workshop/content/784150/$id") {
    if (Test-Path -LiteralPath $path) { throw "Already exists: $path" }
}
$owner = @(Get-Content "$draft/workshopconfig.ini" | Where-Object { $_ -match '^\$OWNER_ID\s+\d+\s*$' })
$lines = Get-Content "$base/script.ini"
$emitters = @(Get-Content "$media/vehicles/bust_skd_14Tr/script.ini" |
    Where-Object { $_ -match '^\$PARTICLE_MOVEMENT train_eletric ' })
if ($owner.Count -ne 1 -or $emitters.Count -ne 2 -or
    $lines -notcontains '$MOVEMENT_POWER_KW 0' -or $lines -notcontains '$MOVEMENT_SPEED 22' -or
    $lines -notcontains '$SKILL_PERSONAL 1' -or $lines -notcontains '$NAME_STR "Test Bicycle 0 kW 22 km/h"') {
    throw 'Unexpected local bicycle or trolleybus definition.'
}
New-Item -ItemType Directory -Path $out | Out-Null
Copy-Item "$draft/previewimage.png" $out
$manifest = @('$ITEM_ID ' + $id
    $owner[0]
    '$ITEM_TYPE WORKSHOP_ITEMTYPE_VEHICLE'
    '$VISIBILITY 2'
    '$ITEM_NAME "Bicycle drive test"'
    '$ITEM_DESC "Local experiment. Never publish."')
$variants = [ordered]@{ Wire = $emitters; Control = @() }
if ($Fuel) {
    $manifest[4] = '$ITEM_NAME "Bicycle fuel test"'
    $tank = '$FUEL_CAPACITY 0.1'
    $zero = '$FUEL_CONSUMPTION_PER_SECOND 0'
    $variants = [ordered]@{
        Tank = @($tank)
        Zero = @($zero)
        Both = @($tank, $zero)
        Low = @($tank, '$FUEL_CONSUMPTION_PER_SECOND 0.00001')
    }
}
if ($Minimum) {
    $manifest[4] = '$ITEM_NAME "Bicycle minimum fuel test"'
    $tank = '$FUEL_CAPACITY 0.1'
    $rate = '$FUEL_CONSUMPTION_PER_SECOND 0.00000001'
    $variants = [ordered]@{
        MinA = @($tank, '$FUEL_CONSUMPTION_PER_SECOND 0.000001')
        MinB = @($tank, '$FUEL_CONSUMPTION_PER_SECOND 0.0000001')
        MinC = @($tank, $rate)
        MinD = @('$FUEL_CAPACITY 0.001', $rate)
    }
}
if ($Scale -or $Micro) {
    $manifest[4] = '$ITEM_NAME "Bicycle speed and tank scale test"'
    $variants = [ordered]@{}
    if ($Scale) {
        foreach ($speed in 35,40,45) {
            $variants["Pace$speed"] = @('$FUEL_CAPACITY 0.1', '$FUEL_CONSUMPTION_PER_SECOND 0.00000001')
        }
        $prefix = 'Tank'
        $powers = 3..6
        $offset = 7
    } else {
        $manifest[4] = '$ITEM_NAME "Bicycle micro tank test"'
        $prefix = 'Micro'
        $powers = 6..9
        $offset = 9
    }
    foreach ($digits in $powers) {
        $variants["$prefix$digits"] = @(('$FUEL_CAPACITY 0.' + ('0' * ($digits-1)) + '1'),
            ('$FUEL_CONSUMPTION_PER_SECOND 0.' + ('0' * ($digits+$offset-1)) + '1'))
    }
}
foreach ($label in $variants.Keys) {
    $speed = if ($label -match '^Pace(\d+)$') { $Matches[1] } else { '22' }
    $folder = 'bike5_' + $label.ToLowerInvariant()
    Copy-Item $base "$out/$folder" -Recurse
    $definition = foreach ($line in $lines) {
        switch ($line) {
            '$NAME_STR "Test Bicycle 0 kW 22 km/h"' { '$NAME_STR "Bike5 ' + $label + ' ' + $speed + ' km/h"' }
            '$MOVEMENT_SPEED 22' { '$MOVEMENT_SPEED ' + $speed }
            '$MOVEMENT_POWER_KW 0' {
                '$MOVEMENT_POWER_KW 5'
                $variants[$label]
            }
            default { $line }
        }
    }
    $definition | Set-Content "$out/$folder/script.ini" -Encoding ascii
    $manifest += '$OBJECT_VEHICLE ' + $folder
}
($manifest + '$END') | Set-Content "$out/workshopconfig.ini" -Encoding ascii
if ($Install) { Copy-Item $out $destination -Recurse }
