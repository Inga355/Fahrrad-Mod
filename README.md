# Soviet Bicycles

Technical proof of concept for Workers & Resources: Soviet Republic. Test Bicycle uses the existing personal road vehicle system and a locally assembled Fiat 126 placeholder. The build was checked against game version 1.2.0.9 (Steam build 26953348). See the [test record](docs/test_results.md) for gameplay validation status.

Use **Test Bicycle 0 kW 22 km/h** (`test_bicycle_0kw_22`) for development. It uses stock trip selection unless the optional Windows range prototype is running.

See the [matched speed experiment](docs/test_results.md#matched-depot-speed-test) for the separate 30 km/h fixture, stock script and comparison with the horse carriage and Fiat. The 22 km/h model remains the control.

## Run the combined dealer, rack and 1,200 m experiment

Build ParkingProbe below. Load a disposable save in Steam and pause. From the repository root run `.\tools\Start-BicycleRange.ps1` in PowerShell, wait for attachment and resume play. The equivalent manual command is `out\ParkingProbe.exe PID 0 --unified`. The launcher now runs until stopped or the game exits. Use `-Seconds 300` for a timed test. Keep the console open. Stop with Ctrl+C and wait for detachment. Stock selection resumes on detach. Trips already chosen can persist.

The current build recognizes `3853762162/test_bicycle_0kw_22` and the optional `1900120123/test_bicycle_0kw_30`. Each recognized search compares the stored road length from the current lot with 1,200 m. Longer candidates are skipped unless the destination matches the tentative reserved lot or required context is missing. This is a per-leg rule. A [1,680.59 m reserved return](docs/test_results.md#confirmed-long-return) completed with the filter active. Chained trips can still lead far from home. A later parking choice can also differ from the early candidate. Combined mode checks final ranking again when the directional link is readable. Manual --limit retains the older range-only experiment. No loader, installation or save conversion is required. Debugger overhead makes this a test tool. See [live evidence and limits](docs/test_results.md#active-bicycle-range-filter).

### Optional local rack fixture

After preparing the registered vehicle draft below, run `.\tools\Build-TestRack.ps1 -GameRoot "D:\SteamLibrary\steamapps\common\SovietRepublic"` with your installation path. The builder reads the owner from that local draft. Keep all generated output private. The synthetic number 1900120120 is local only. Never publish or update a Steam item with it. Stop if this number is already in use locally or in subscriptions.

Copy the complete new `out/1900120120` directory into `media_soviet/workshop_wip`. Load a disposable save and search Workshop buildings for **Test Bicycle Rack**. Connect it to a road near housing. It looks like the six-space small lot. Each instance is identified automatically when considered. No map number is needed. Normal lots accept both models. See [combined tests](docs/test_results.md#combined-parking-and-range).

Pause and detach before loading another save. Restart the helper after loading. With the helper stopped the fixture is ordinary parking. Keep both drafts for dependent saves. To remove the experiment, exit and move only the test draft outside WIP, then use a save from before placement.

### Optional local bicycle dealer

Run `.\tools\Build-TestRack.ps1 -GameRoot "D:\SteamLibrary\steamapps\common\SovietRepublic" -Dealer` after preparing the vehicle draft. Check that 1900120121 is unused in WIP and subscriptions. Copy the complete generated `out/1900120121` folder into `media_soviet/workshop_wip`. Never publish this synthetic item. Reload a disposable save and search Workshop buildings for **Test Bicycle Dealer**. Provide workers, eligible residents, road access and available parking. Keep the draft installed for dependent saves.

Rebuild ParkingProbe and use the same combined launcher. Only the registered bicycle can be handed to citizens by this dealer on the tested path. Ordinary dealers stay mixed. The default launcher filters fresh purchase lists while the simulation runs. Supply bicycles only. An unwanted car occupies space, attracts repeated checks and may sell whenever the helper is inactive, including around reload. Pause and detach before loading. Restart after loading. See [dealer evidence](docs/test_results.md#bicycle-dealer).

### Bicycle dealer purchase test

1. Start the default launcher as described above with purchase dialogs closed.
2. Resume normal speed. Open ruble purchases at Test Bicycle Dealer and enable **Workshop objects**. Expect only the eligible 22 and 30 km/h models. The second model has only been checked offline with this filter. With Workshop disabled the list can be empty. Stop before buying if cars appear.
3. Check an ordinary dealer for stock cars. No helper change or pause is needed between purchases and trips.

The observed game threads have different roles. Recheck on each setup. See [unified test results](docs/test_results.md#unified-session). Legacy `--combined` omits purchase filtering. Legacy `-PausedShopping` is for paused diagnostics only.

The filter acts when the list is built. Cached entries, direct deliveries and other purchase paths have no transaction guard. See [purchase tests](docs/test_results.md#dealer-purchase-catalog).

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

## Optional live parking diagnostic

[ParkingProbe](tools/ParkingProbe.cpp) observes candidate searches on Windows x64, game 1.2.0.9, Steam build 26953348. Observation is the default. The explicit `--unified`, `--catalog`, `--combined`, `--limit`, `--trip-test` and `--rack-test` modes can change selection. See [measurements](docs/test_results.md#live-parking-diagnostic) and [build-specific offsets](docs/technical_analysis.md#local-destination-selection-analysis).

Build from the repository root in an x64 Visual Studio Native Tools command prompt with the Windows SDK.

```bat
if not exist out mkdir out
cl /nologo /std:c++17 /EHsc /W4 /O2 /MT /Foout\ParkingProbe.obj /Feout\ParkingProbe.exe tools\ParkingProbe.cpp
tasklist /FI "IMAGENAME eq SOVIET64.exe"
out\ParkingProbe.exe PID 300
```

Run the standalone policy checks from the same prompt with `cl /nologo /std:c++17 /EHsc /W4 /Foout\RangeTest.obj /Feout\RangeTest.exe tools\BicycleRangeTest.cpp && out\RangeTest.exe`.

Replace PID with the running game's numeric process ID. Load a disposable save first. Use one debugger only. The tool checks the executable hash and live instructions, temporarily sets hardware breakpoints on game threads and resumes execution after each observation. Debugging can stall or disrupt the game. Keep console output flowing. No game code, files or simulation values are patched.

Timed runs accept 1–1800 seconds. Only `--unified` also accepts 0 for no timer. Stop with Ctrl+C or create an empty `ParkingProbe.stop` in the launch directory. Wait for `Detached.` before closing the terminal. Remove the marker before reuse. Avoid forced termination. If cleanup fails, restart the game from the disposable save before retrying. Revalidate every offset on a new build.

Output is console-only. Up to 256 distinct candidate rows are printed, with aggregate counts including repeats. Each exact registered model receives a trial classification. Treat possible home matches as provisional. An observed candidate may fail later game checks.

Append `--education` to replace site 1 with the education age check while keeping sites 2 and 3 and the prerequisite counter. This mode reports up to 64 linked vehicle samples and counts all tier 1 checks and early exits. Match rounded ages, education and vehicle against the open citizen panels. The probe reads no names. For ages above 6 through 15 with education below 1, it also samples the prerequisite and site 2, capped at 48 rows per stage and vehicle presence category. See the [household test](docs/test_results.md#education-age-check) and [confirmed site 2 observations](docs/test_results.md#live-education-parking-search).

## Project notes

- [Technical analysis](docs/technical_analysis.md)
- [Test results and reproducible game tests](docs/test_results.md)
- [Architecture](docs/architecture.md)
- [Roadmap](docs/roadmap.md)

### Optional live experiments

Use a disposable save and one probe at a time. Replace PID with the running SOVIET64 process ID. Stop with Ctrl+C and wait for Detached. A file named ParkingProbe.stop in the working directory also requests shutdown. Remove it before the next run.

- `out\ParkingProbe.exe PID 1800 --family-test` observes stock selection, linked riders and order occupants on the test bicycle and Fiat. Check the citizen panels for the actual activity. A parking search alone cannot distinguish school, shopping and leisure.
- `out\ParkingProbe.exe PID 1800 --trip-test` starts with unrestricted selection. Once a test bicycle has a recorded route longer than 1,200 m back to its reserved lot from its current lot, the normal bicycle filter activates for the rest of the session. This affects all matching bicycles. Match the same positive bike label across remote lot, active return order and reserved lot. Check the vehicle panel for continuous travel.

See [live experiment results](docs/test_results.md#single-seat-and-return-experiments).

## Bicycle-only parking experiment

Use the same build and disposable-save precautions as above. These two modes run separately from the range experiment. Do not start the range launcher at the same time.

1. Run `out\ParkingProbe.exe PID 600 --rack-audit`. Compare candidate IDs before and after adding one connected empty lot. Check the building in the game. Stop if the ID is ambiguous.
2. Pause before switching probes. Detach and run `out\ParkingProbe.exe PID 1200 --rack-test LOT_ID` with that positive decimal ID. Resume only after attachment. IDs are local to the current map. Never load a save, demolish or replace the lot while attached.
3. Offer the registered bicycle and a stock Fiat through a staffed dealer. Keep an ordinary alternative available. Check the selected home, actual arrival and visits from other lots. A skip reports an attempted rejection. The final counters verify redirects. Stock means the game still decides.
4. Pause before detaching. Future choices revert immediately. Earlier reservations and trips survive. Reload a clean disposable baseline for a fresh comparison.

Only registered bicycles are eligible for new assignments at the selected lot on the covered paths. Ordinary lots remain available to both. Existing home returns are protected. Manual purchases, transfers and other paths may bypass the experiment. No persistent building marker or custom geometry is installed. See [parking evidence](docs/test_results.md#bicycle-only-parking) and [implementation limits](docs/technical_analysis.md#parking-access).
