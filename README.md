# Soviet Bicycles

Technical proof of concept for Workers & Resources: Soviet Republic. Test Bicycle uses the existing personal road vehicle system and a locally assembled Fiat 126 placeholder. The build was checked against game version 1.2.0.9 (Steam build 26953348). See the [test record](docs/test_results.md) for gameplay validation status.

Use **Test Bicycle 0 kW 22 km/h** (`test_bicycle_0kw_22`) for development. It runs as a standalone Workshop vehicle with stock private trip selection. The proposed bicycle distance limit is still under investigation.

## Build and load locally

1. From the repository root in PowerShell, run:

   ```powershell
   .\tools\Build-TestBicycle.ps1 -GameRoot 'D:\SteamLibrary\steamapps\common\SovietRepublic'
   ```

   The builder copies the required assets from your game installation into `out/test_bicycle`. Move the generated folder aside before rebuilding. Keep the payload local because it contains game assets.
2. Run `.\tools\Build-FuelVariants.ps1 -Include ZeroPower22` to generate the selected vehicle from that baseline. In the game's Workshop menu, open Your Items (WIP) and create a vehicle item named **Soviet Bicycles PoC**. Use the personal car subtype if prompted. Supply a local square PNG preview and a text description if the form requests them. Use the local creation action and leave publishing untouched.
3. In `media_soviet/workshop_wip/<generated ID>/`, copy the entire `out/test_bicycle_0kw_22` folder next to `workshopconfig.ini`. Add the following line once before `$END`. Keep the generated item and owner metadata.

   ```ini
   $OBJECT_VEHICLE test_bicycle_0kw_22
   ```

4. Refresh the WIP item or restart the game. Use a new disposable republic and look for **Test Bicycle 0 kW 22 km/h** in the personal car catalog. If the item fails to load, first check the folder layout and search the game root's `log.html` for the item ID, `test_bicycle_0kw_22`, and parse or asset errors. [WIP vehicle packaging example](https://steamcommunity.com/app/784150/discussions/0/4842022494091830433/)
5. Keep the generated WIP ID and the vehicle folder name stable across save and reload checks. To disable the test, exit the game and move only the PoC WIP folder out of `workshop_wip`. Keep it available for test saves that reference it.

## Build the fuel test variants

For the original 17 kW control, copy `out/test_bicycle` into the WIP item and register `$OBJECT_VEHICLE test_bicycle`.

Run `.\tools\Build-FuelVariants.ps1` after building `out/test_bicycle`. To add the zero-power variant to an existing setup, run `.\tools\Build-FuelVariants.ps1 -Include ZeroPower`. Copy the generated folders from `out` next to the baseline in the local WIP item. Add each corresponding registration once before `$END` in `workshopconfig.ini`.

```ini
$OBJECT_VEHICLE test_bicycle_no_consumption_entry
$OBJECT_VEHICLE test_bicycle_1kw
$OBJECT_VEHICLE test_bicycle_0kw
```

Reload the test republic and search for **Test Bicycle No Consumption Entry**, **Test Bicycle 1 kW**, or **Test Bicycle 0 kW** in the vehicle catalog. The first variant omits `$MOVEMENT_CONSPUMPTION`. The other two retain that entry and set `$MOVEMENT_POWER_KW` to their respective values.

## Build the speed test variants

For the optional 25 km/h control, run `.\tools\Build-FuelVariants.ps1 -Include ZeroPower25` after building `out/test_bicycle`. Copy the generated folder into the local WIP item. Register each installed variant once before `$END`.

```ini
$OBJECT_VEHICLE test_bicycle_0kw_22
$OBJECT_VEHICLE test_bicycle_0kw_25
```

The 18 and 25 km/h variants remain available as controls. See the [speed comparison](docs/test_results.md#zero-power-speed-comparison).

## Project notes

- [Technical analysis](docs/technical_analysis.md)
- [Test results and reproducible game tests](docs/test_results.md)
- [Architecture](docs/architecture.md)
- [Roadmap](docs/roadmap.md)
