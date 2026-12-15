# Technical analysis

## Evidence labels

- **Practically tested and confirmed** applies to an observed result. The test record distinguishes local file/build checks from game simulation.
- **Documented, but not tested** applies to published behavior awaiting a local run.
- **Technically suspected** applies to a plausible mechanism inferred from evidence.
- **Not supported** applies to a feature absent from the reviewed public interface. Engine internals may have additional capabilities.
- **Further investigation required** applies where evidence is insufficient.

## Local installation and tools

**Practically tested and confirmed.** Steam app 784150 is installed at `D:\SteamLibrary\steamapps\common\SovietRepublic`. `appmanifest_784150.acf` reports build 26953348. The existing game log reports v1.2.0.9 (64 bit DX11.1). `ModelViewer.exe`, vehicle content, Early Start vehicle definitions under `media_soviet/dlc3/vehicles`, and the local Workshop WIP directory are present. DLC data on disk alone does not establish entitlement. [Steam build record](https://steamdb.info/patchnotes/26953348/)

**Documented, but not tested.** The game supports Workshop vehicle definitions, materials and models, building scripts, an in-game building editor, and a WIP item workflow. ModelViewer supports model/material preparation. The PoC uses existing NMF assets and requires no conversion tools. [General modding](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/General_modding) - [Vehicle script reference](https://steamcommunity.com/sharedfiles/filedetails/?id=1861143159)

## Configuration evidence

| Reference | Local evidence |
| --- | --- |
| `vehicles/personal_f126/script.ini` | Road vehicle, passenger resource, `$SKILL_PERSONAL 1`, four seats, 95 km/h, 0.58 t, 17 kW, consumption field set to zero, three sound bindings. Its particle line is prefixed with a minus. |
| `dlc3/vehicles/h_single/script.ini` | Road vehicle with passenger capacity one and personal skill flag. `$HORSE`, `$SINGLE_HORSE_POWER`, horse materials, and state-specific NMF/NAF pairs invoke the horse presentation and propulsion path. |
| `dlc3/vehicles/h_covered/script.ini` | Covered freight vehicle with four horse attachments, horse sound definitions, 0.55 t empty weight, no explicit motor power/speed. |
| Installed Workshop item 3642818307, `CartHorse/script.ini` | Telega uses the road vehicle and horse attachment with a covered/general cargo configuration. Its material provides a local example of `$TEXTURE_MTL`. |
| Workshop Stadion S11 | Public moped precedent. Item 2515826157 was absent from the detected Workshop library. Its script and fuel behavior remain unverified. [Workshop listing](https://steamcommunity.com/sharedfiles/filedetails/?id=2515826157) |

## Private riding horses

**Documented, but not tested in play.** The installed 1.2.0.9 build (Steam build 26953348) has four stock single-rider definitions under `dlc3/vehicles` (`h_single`, `h_single2`, `h_single3`, `h_single4`). Each is a road passenger vehicle with capacity one, `$SKILL_PERSONAL 1`, `$HORSE 0.0 0.0 0.0 single`, and `$AVAILABLE 1850 1937`. Their `$SINGLE_HORSE_POWER` values are 2.0, 1.8, 2.3 and 3.0 respectively. These are configuration values. The scripts declare no `$MOVEMENT_SPEED` cap that can be compared directly with the bicycle's 18 km/h, so loaded road speed and corner recovery need measurement. Each definition references horse animation states and horse sounds. The stock content and those assets are part of Early Start. An isolated Workshop vehicle using the horse tokens with original assets would need a separate entitlement test before promising base-game compatibility. [Horse update release notes](https://store.steampowered.com/oldnews/?appgroupname=workers+&appids=784150&enddate=1780297200&feed=steam_community_announcements)

**Documented, but not tested in play.** `dlc3/buildings/h_dealer/building.ini` combines `$TYPE_CAR_DEALER` with `$HORSE_WORKPLACE`, covered fuel storage and `$VEHICLE_PARKING_PERSONAL` entries. `h_feeder1/building.ini` uses `$TYPE_GAS_STATION` with covered fuel storage. The release notes describe horse stamina, and the next update records horse consumption in crop statistics. The stock definitions therefore give us a dealer and supply infrastructure to test. Exact rider assignment, use of ordinary parking by a stock private horse, and its feed or rest requirements on citizen trips still need an in-game check. No per-vehicle feed or stamina exemption was found in the four riding-horse scripts. [Horse update release notes](https://store.steampowered.com/oldnews/?appgroupname=workers+&appids=784150&enddate=1780297200&feed=steam_community_announcements) | [Follow-up patch notes](https://steamdb.info/patchnotes/21293390/)

**Further investigation required.** The reviewed riding-horse definitions contain no explicit vehicle width or passing rule. The `WIDTH` entries in `paths/pathtypes.ini` describe roads. A visually narrower horse might still occupy an ordinary lane, and a passing test must distinguish use of the opposing lane from same-lane passing. Keep the 0 kW private road vehicle as the baseline for the next comparison. A horse-based candidate would earn a change of basis by showing a measurable trip or traffic advantage and meeting the supply-free requirement. [Traffic and passing rules](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Traffic_simulation) | [Horse comparison protocol](test_results.md#stock-private-horse-comparison)

## Bicycle configuration

| Test Bicycle entry | Intended behavior |
| --- | --- |
| `$TYPE VEHICLETYPE_ROAD`, `$SKILL_PERSONAL 1` | Standard road and personal ownership code paths. |
| `$NAME_STR "Test Bicycle"` | Local English name. |
| `$AVAILABLE 1930 3000` | Starts in 1930, with 3000 as the documented open-ended convention. |
| `$MOVEMENT_SPEED 18`, `$MOVEMENT_EMPTY_WEIGHT 0.02` | 18 km/h and 20 kg empty mass. Runtime clamping and physics remain untested. |
| `$RESOURCE_TRANSPORT_TYPE RESOURCE_TRANSPORT_PASSANGER`, `$RESOURCE_CAPACITY 1` | Passenger configuration with one seat. Confirm ownership and actual occupancy in the game. |
| `$COST_RUB 4300`, `$COUNTRY 39006`, `$MOVEMENT_POWER_KW 17` | Donor market and propulsion values held fixed for the initial experiment. Market eligibility and the effect of inherited power on acceleration and fuel need checking. |
| `$MOVEMENT_CONSPUMPTION 0` | Existing spelling and donor value. Both vehicles consumed fuel with this setting in the first depot transfer. |
| Sound and particle entries omitted | No explicit vehicle sound bindings or exhaust particles. Check fallback sounds, visible particles, and any simulation-level emissions separately. |
| `$TEXTURE_MTL 0 diffuse.dds` | Diffuse texture resolved beside the material. The other slots use shared game textures. |

## Fuel experiments in order

1. **Consumption setting (practically tested and confirmed).** All 88 matching base road scripts set `$MOVEMENT_CONSPUMPTION` to zero, including ordinary cars. The first controlled depot transfer confirmed positive fuel consumption for both vehicles. See [Test results](test_results.md#first-in-game-fuel-comparison). Omitting the entry at 17 kW and retaining it at 1 kW both resulted in fuel use on the follow-up transfer. These trials establish that zero, omission and 1 kW do not eliminate consumption. Whether the token is ignored or selects default computation remains open. [Variant measurements](test_results.md#depot-transfer-with-separate-fuel-variants)
2. **Disable the fuel requirement - zero-power behavior practically tested.** No explicit per-vehicle fuel toggle was found. Setting `$MOVEMENT_POWER_KW 0` on the existing road vehicle removed the fuel gauge, exposed voltage and power gauges, and allowed the vehicle to start and drive on a conventional road with vehicle fuel enabled. The broader energy and private-ownership behavior requires further testing. [Zero-power test](test_results.md#zero-power-road-vehicle)
3. **Maintain a full tank - technically suspected via runtime extension.** No public configuration mechanism was found. A full indicator could still hide fuel purchases, startup gates, station reservations, or failure after reload. Treat this as a fallback experiment and measure those separately.
4. **Exclude only bicycles from consumption and refueling - technically suspected via runtime extension.** Verify that a supported API can identify the PoC vehicle and scope both movement consumption and refueling decisions, including after reload. Existing cars must continue to consume and seek fuel normally. No reviewed public API provides a documented bicycle fuel exemption.

## What the first fuel run says about travel time

**Practically tested and confirmed.** The 17 kW vehicles started at 17.68 L. The prototype used 3.92 L over a displayed 0.22 km and the stock F 126p used 1.31 L over 0.23 km. That is 2.99 times the fuel per transfer or approximately 3.13 times per displayed kilometre. Both configurations are in the same documented personal-car weight band (0-2 t). The trial changed vehicle definitions and did not time either trip, so it cannot identify the effect of travel time alone. [Local measurements](test_results.md#first-in-game-fuel-comparison)

**Documented, but not tested on a controlled route in 1.2.0.9.** The community wiki's moving-time approximation gives distance per litre as 57.09 * average speed in km/h divided by power in kW. Under that model the observations imply average speeds of approximately 16.7 km/h and 52.3 km/h respectively. Both fit the configured limits. These are model estimates from the fuel data and require independent timing to verify. 3Division's historical report describes a speed correction intended to keep consumption per distance approximately stable when the same vehicle is slowed down. It also lists maximum speed, weight band, load and acceleration as inputs. Treat the two accounts as competing models for the current build. [Energy management wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Energy_management) | [3Division report 58](https://www.sovietrepublic.net/post/report-for-the-community-58/)

**Next comparison.** First compare two fresh instances of the same stock F 126p on the same road, using a lower posted speed limit for the second run. Keep game speed, weather, passengers, endpoints and road surface fixed. Time movement at fixed simulation speed and record fuel and odometer at departure and arrival. Include a stationary baseline and use a longer run or repeat the transfer for sufficient gauge resolution. Moving-time consumption predicts similar litres per moving second and more litres per kilometre at the lower speed. Distance-based consumption predicts similar litres per kilometre and fewer litres per moving second. The separate omission and low-power checks establish fuel use for those definitions. They do not resolve the time-versus-distance question because neither moving time nor posted speed was controlled in that run.

**Implications for a fuel-free vehicle.** In the installed base and Early Start road folders all 241 active occurrences of the consumption token use zero. The only explicit zero-power occurrences found there are four Early Start wagon definitions. Lowering power may reduce the consumption rate, but the documented power-based tank sizing may shrink the tank proportionally, leaving refueling frequency similar. This trial must track starting tank, usable range, motion from rest and on slopes, and small-value clamping. Zero power is a boundary case with a different instrument panel and observed self-propulsion. Validate the resource accounting and citizen-owned operation before selecting it as the default prototype. [Vehicle script reference](https://steamcommunity.com/sharedfiles/filedetails/?id=1861143159) | [Energy management wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Energy_management)

Horse propulsion is a separate no-petroleum candidate with a feed supply requirement. A permanent full tank could mask the requirement and needs separate checks for station detours and empty-tank starts. If self-propelled classic variants still require supplies, the functional target is a vehicle-specific exemption from both consumption and refueling while retaining private-car behavior. No public interface reviewed provides that exemption. A loader decision should depend on supported access for the exact build and a regression check that stock cars continue refueling. [Early Start feeding yard patch](https://store.steampowered.com/news/posts/?appids=784150&enddate=1756240239&feed=steam_community_announcements)

## Full-tank feasibility and data cost

The community wiki describes station search below about 20% full. The post-transfer depletion run establishes a stop at zero without a reachable station. The exact search threshold remains unmeasured on 1.2.0.9. The owner reports from gameplay that searches do not start above 50%. Use that as a working assumption when evaluating a future 75% refill trigger. A full-tank method would need to keep the value visible to the engine above the applicable threshold before the refueling decision, including at purchase and reload. An already assigned station destination or an empty-tank flag could require separate handling. [Energy management wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Energy_management) | [Local depletion test](test_results.md#empty-tank-follow-up)

The installed `media_soviet/scripts/SOVIETInstructions.txt` declares `Vehicle.GetDataByIndex` and exposes `fFuel_Current`, `fType_FuelCapacity`, `bFuel_NoFuel` and `sIdent` in the vehicle data structure. The reference provides no documented operation to write the live tank value back. The public loader headers reviewed likewise expose no documented fuel setter. Treat these fields as a telemetry candidate pending an in-game script check. [Pyrois guide](https://steamcommunity.com/sharedfiles/filedetails/?id=2979375336) | [TesmioLoader header](https://github.com/MaxLegend/TesmioLoader/blob/master/src/tesmio_api.h) | [RML header](https://github.com/Ultimate-Universe/WRSR-RepublicModLoader/blob/main/Source/include/rml_api.h)

A future implementation should use the existing live tank value and stable vehicle identity. Replacing a value in memory needs no history, extra save file or per-update log. If a refill method becomes available, test replenishing only when a bicycle's level crosses a high threshold with ample headroom over the search threshold. Use an aggregate refill count and rate-limited diagnostic output for tests. Verify station reservations, stock-car behavior, fuel statistics, reload, log growth and simulation time at representative fleet sizes.

## Private trip distance

**Documented, but not tested in 1.2.0.9.** Citizens using personal cars select destination parking within 2.5 km of the car's current parking lot, measured along the road. They walk the remaining leg to the destination building. Multiple trips can start from different parking lots during the same outing. The documented limit applies to automatic private trips, so manual depot transfers do not test it. [Citizens wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units#Personal_cars) | [Guide to Personal Cars](https://steamcommunity.com/sharedfiles/filedetails/?id=2840936507)

**Practically tested and confirmed.** Test Bicycle 0 kW retains `$SKILL_PERSONAL 1`. The stock dealer assigned it to a resident. The resident used ordinary parking to commute to work and then drove from work to a second parking lot to shop, without manual routing. [Dealer and private trip test](test_results.md#dealer-allocation-and-private-trips) | [Commute and shopping follow-up](test_results.md#shorter-route-to-the-second-shopping-centre)

**Practically tested and confirmed.** A resident chose the original Inkershta shopping centre and travelled about 1.69 km toward it on the 22 km/h variant. The shopping need remained unmet after the vehicle timer approached four hours. The shorter 1.21 km commute succeeded on the 18 km/h variant. These observations are sufficient for choosing a shorter target distance for the prototype. [Private trip distance results](test_results.md#private-trip-distance-test)

**Documented, but not tested locally.** TesmioLoader's separate Walking Distance plugin targets WRSR 1.2.0.9 and documents a `car_distance` setting, expressed in metres. It sets the shared limit when building parking connections. Setting it to 1200 would reduce the range for ordinary cars as well as bicycles. Existing connections are stored in the save. The plugin documents an optional regeneration on load for applying the global setting to existing connections. Its design identifies where parking distances are calculated and stored. [Walking Distance internals](https://github.com/MaxLegend/TesmioLoader/blob/master/docs/12-walking.md) | [Workshop release](https://steamcommunity.com/sharedfiles/filedetails/?id=3773771138)

**Technically suspected.** Three candidate loops in the installed executable can support a bicycle-specific filter. The proposed rule allows up to 1,200 m of routed road distance from the current lot before committing to a destination. Preserve the game's normal home return. [Local evidence](#local-destination-selection-analysis) | [Architecture](architecture.md#private-bicycle-destination-selection)

**Not supported by the reviewed configuration and scripting interfaces.** No setting for a model-specific private trip limit was found in the stock definitions, local `paths/pathtypes.ini`, or installed scripting reference. `Building_ParkingBuilding_GetID` and `Building_ParkingBuilding_GetDistance` expose existing connections to scripts. Vehicle schedule operations are also documented. The reference provides no documented way to filter destinations in the citizen's automatic selection. Refueling search can redirect a vehicle already travelling and would couple the distance rule to fuel state. A strict bicycle-specific cap needs control of destination eligibility before departure.

**Documented, but not tested as a range control.** The stock minimum-speed sign filters road access by vehicle capability. Placing it on every exit of an isolated district can constrain where a slow vehicle can go in a test. It also affects other vehicles below the threshold and its boundary is defined by the road layout. The citizen wiki describes a separate rule for returning a private car to its home lot. A future bicycle-specific filter should allow a homebound leg and test that behavior separately. [Traffic signs](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Traffic_simulation#Minimum_speed_limit) | [Personal cars](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units#Personal_cars)

### Local destination selection analysis

**Practically tested and confirmed offline.** Read-only inspection used the installed LLVM disassembler, the PE exception table, the installed script declarations and the existing disposable **Bicycle Range Comparison** save. The target was SOVIET64.exe 1.2.0.9, Steam build 26953348, PE timestamp 0x6B05A574, SHA-256 `3EB4649C01C6A4E01F86ACE3BD8135D6359EC3774CF93E17AB69C0F1B65E6D28`. All addresses below are relative to the image base for that exact executable. They describe static observations. Runtime coverage and safe interception remain open.

The local connection builder at `0x1480A0` loads 2500.0 at `0x148196` and fills the vector at building offset `+0xCC0`. The start and end pointers are eight bytes apart. Each parking entry occupies `0x78` bytes. Its target pointer is at `+0x08`. The builder copies a path result float at `0x148352` into the entry at `+0x70`. The copy routine at `0x2247F0` and serializer at `0x207D30` independently reference that field. Walking entries have a different stride and distance offset. The upstream [connection analysis](https://github.com/MaxLegend/TesmioLoader/blob/master/docs/12-walking.md) provided the starting point. Use the local parking layout for this build.

Three loops load each destination, check building type 38 (parking in the installed script reference), check capacity, and examine walking connections from that lot. Each already has a branch that skips a rejected candidate. The dispatcher near `0x875755` calls all three on different paths.

| Routine | Read candidate | Advance to next candidate | Context leading to the vehicle at loop entry |
| --- | --- | --- | --- |
| `0x865F70` | `0x866960` | `0x866D92` | Saved second argument at frame offset `+0x1F8`, then pointer at `+0x688` |
| `0x869C40` | `0x86A0F0` | `0x86A453` | Saved second argument at frame offset `+0x108`, then pointers at `+0xC8` and `+0x688` |
| `0x86B820` | `0x86BE70` | `0x86C1E0` | Second argument copied to frame offset `-0x48`, then pointer at `+0x688` |

All three obtain the source lot through vehicle offset `+0x4F0`. Vehicle save and load routines at `0x6FA7D0` and `0x6FC420` use the type pointer at `+0x1748` and a null-terminated identifier at type offset `+0x200`. The local vehicles.bin contains the exact identifier `3853762162/test_bicycle_0kw_22`. Match the full registered identifier for each supported item. A published item can have a different prefix. Verify pointer validity and context lifetime on every loop iteration before using these observations in a runtime extension.

**Practically tested and confirmed offline.** In buildings_game.bin the parking serializer's 36-byte header carries the target ID at byte zero and a float at byte 16. Matching reciprocal records agreed within 0.001 m. Applying the proposed inclusive comparison offline gives the following results. IDs are local to this save.

| Connection | Approximate stored length | Proposed bicycle decision |
| --- | ---: | --- |
| Medium lot 28 to small lot 33 | 1,042.68 m | Eligible |
| Medium lot 28 to small lot 25 | 1,668.93 m | Skip |
| Small lot 33 to small lot 25 | 666.46 m | Eligible by leg |

These are connection lengths. Vehicle odometers can include parking manoeuvres and other travel. A two-stop outing from 28 through 33 to 25 illustrates the long return problem. Both outward legs fit individually, while the direct return exceeds the budget. An optional second check could require a viable route from each candidate back to the reserved home lot within budget. Use the return direction on asymmetric networks. Always allow an actual home return, including after road changes.

**Further investigation required.** Confirm the association of each loop with work, shopping, other needs and shared or claimed vehicles. Check special return paths and whether any destination is committed elsewhere. On a copied save, observe candidate IDs, model identity, distance and outcome before enabling a filter. Then verify inclusive boundary behavior, alternative selection, ordinary cars, a multi-stop return and reload with the extension disabled. Keep diagnostics bounded. The inspection used no external plugin and made no runtime or save changes.

## Speed and acceleration

**Practically tested and confirmed.** The 18 and 22 km/h variants reached their configured speeds with one passenger. The 25 km/h variant ran in depot transfers and showed 21 km/h on one moving sample and 9 km/h elsewhere. The selected configuration is 22 km/h at 0 kW and 0.02 t. The sampled runs do not establish an independent acceleration or cornering setting. [Private trip measurements](test_results.md#private-trip-distance-test) | [Speed comparison](test_results.md#zero-power-speed-comparison)

**Documented, but not tested for this prototype.** `$MOVEMENT_SPEED` sets the vehicle speed limit. `$MOVEMENT_HILL_SPEED` and `$MOVEMENT_HILL_ACCELERATION` govern slope response. Installed stock personal cars such as `dlc3/vehicles/personal_f500/script.ini` use the slope tokens. The reviewed references and installed road definitions expose no dedicated parameter for acceleration on level roads or speed in bends. Power and mass are separate parameters. In this prototype 1 kW reintroduced fuel consumption, and the vehicle panel already observed a rise from 0.02 t empty to 0.09 t occupied. Lowering the configured 20 kg would change the target mass. [Vehicle script reference](https://steamcommunity.com/sharedfiles/filedetails/?id=1861143159)

**Technically suspected.** Community observations suggest the configured maximum affects speed in bends. The diagnostic 22 and 25 km/h variants keep 0 kW, 20 kg and the same model. Keep the configured speed and destination eligibility independent. [Community observation](https://steamcommunity.com/app/784150/discussions/0/4415299330247144138/)

## Native loader assessment

- **TesmioLoader - documented, but not tested.** The standalone launcher loads a native DLL into the game and supplies a plugin SDK. The upstream resource and deposit examples establish a plausible route for future custom resources. The Workshop lists TesmioLoader 0.4.6 for this exact game version. Use a matching release and verify plugin compatibility independently. The examples do not establish bicycle-specific fuel behavior. [Upstream](https://github.com/MaxLegend/TesmioLoader) | [0.4.6 Workshop release](https://steamcommunity.com/sharedfiles/filedetails/?id=3773169177)
- **Republic Mod Loader - documented, but not tested.** RML 1.0.1 documents native API 1, Tesmio API 3/4 compatibility and an exact-build symbol cache. Upstream explicitly tested that release against 1.1.1.9. Compatibility with local 1.2.0.9 and the required vehicle callbacks remains open. Loader compatibility does not guarantee that a plugin's engine targets match. [Upstream](https://github.com/Ultimate-Universe/WRSR-RepublicModLoader) - [SDK](https://github.com/Ultimate-Universe/WRSR-RepublicModLoader/blob/main/Source/docs/PLUGIN_SDK.md)

## Follow-on feasibility

| Request | Assessment |
| --- | --- |
| Vehicle-specific parking assignment | **Not supported** by the reviewed interface. Parking eligibility by citizen age, education and loyalty is documented. A separate [runtime experiment](#parking-access) filters known selection paths. |
| Bicycle-only dealers | **Confirmed** for automatic handover with the combined helper. A per-model catalog filter is **not supported** by the reviewed building interface. |
| Reduced parking dimensions | **Technically suspected** through custom geometry and station placement. Vehicle bounding box, approach clearance and coexistence with ordinary cars require tests. |
| Animated rider | **Further investigation required.** Horse state animations and driver attachment provide local precedents. Neither establishes a pedal animation linked to road speed. |
| Bicycle production in existing vehicle plants | **Documented, but not tested.** Road vehicles use blueprints and vehicle production lines with costs derived from vehicle statistics. Confirm availability, input list and delivery to the dealer for this vehicle. |
| Additional vehicle production materials | **Further investigation required.** A factory consuming resources and a vehicle blueprint costing resources are distinct systems. Evidence is needed for overriding per-blueprint inputs. |
| Rubber as a trade resource | **Not supported** by the reviewed classic content interface. Loader resource examples make a prototype plausible. Check storage, transport, customs pricing, trade, and save migration before relying on it. |
| Alternative recipes in one building | **Not supported** as a documented player-selectable general recipe mechanism. Separate variants can represent alternate processes if stock building recipes suffice. |
| Separate cycleways | **Not supported** as a documented bicycle-specific routing network. A restricted road corridor could be explored, subject to verified access controls and normal road pathfinding. |

[Personal vehicle routing](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units) - [Dealer](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Car_dealer) - [Parking and production](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Question_and_answers) - [Vehicle costs](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Vehicles)

### Live selection evidence

**Practically tested and confirmed.** The [live results](test_results.md#live-parking-diagnostic) extend the offline analysis above. ParkingProbe samples the candidate loads seven bytes after each listed loop entry. Sites 1 and 3 expose the model and stored road distance together before the ordinary checks. This makes a selective road-distance comparison feasible there. Safe control flow changes and full coverage remain unverified.

**Technically suspected.** Site 2 may serve education trips involving another household member. Local disassembly shows age and education checks, a caller near `0x86870D` iterating linked records and another near `0x873CC4` supplying mode −2. The prerequisite at `0x86A089` admits a nonnegative signed low ECX or −2. Mode −1 skips the search. Passing still requires suitable context. The fourth breakpoint counts these observations and independently samples the linked vehicle pointer. A failed pointer read also counts as absent. The subsequent [education test](test_results.md#live-education-parking-search) verified the site 2 candidate layout with a stock Fiat. All three observed loops expose model and road distance. Only sites 1 and 3 have live bicycle evidence. The full set of trip purposes remains open.

**Further investigation required.** Correlate destination commitment and return purpose with visible trips before redirecting any branch. The pointer at vehicle offset `+0x4F8` is provisional. No external loader is required for observation. Debugger overhead makes these runs unsuitable for timing benchmarks.

### Active range prototype

**Implemented for Steam build 26953348 only.** In limit mode, each breakpoint moves 18 bytes past the observed candidate load to the first conditional rejection. The game has already loaded the target into R13 (sites 1 and 2) or R14 (site 3). Verify it against the connection entry. Leave an existing rejection untouched. Otherwise, when the policy rejects a candidate, resume at the stock increment and read back the suspended thread's instruction pointer. Apply this before diagnostic deduplication.

| Site | Conditional branch RVA | Stock advance RVA |
| --- | --- | --- |
| 1 | 0x866979 | 0x866D92 |
| 2 | 0x86A109 | 0x86A453 |
| 3 | 0x86BE89 | 0x86C1E0 |

The fourth breakpoint observes vehicle and building arguments at 0x6AFAC0, capped at 256 readable samples each for the bicycle and Fiat. Local code at 0x86F24E loads vehicle +0x4F8 as a destination before calling this routine at 0x86F271 and adding a reservation. This supports protecting that lot. It does not prove all return paths use it. Order arguments alone cannot establish arrival. See the [active tests](test_results.md#active-bicycle-range-filter).

### Children

**Documented, untested with bicycles.** The [citizen guide](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units) distinguishes nearby kindergarten care from school attendance. The observed education routine rejects age at or below six before its parking loop. Kindergarten access needs separate investigation. The Fiat search establishes that a linked adult vehicle can enter education selection. Passenger boarding on the one-person bicycle remains unknown. Compare a qualified household with the same school and a Fiat control. Record passengers, school arrival and parent destination separately and keep one vehicle definition.

**Technically suspected.** At 0x86EFB6–0x86F013 a citizen with a destination and no personal vehicle can follow the linked person's vehicle pointer. When its current lot matches, the code appends the citizen to a vehicle list at +0x4A8 and records the vehicle at citizen +0x60. This is consistent with boarding. No seat-count check is visible in that short block. Earlier eligibility checks or later processing may still enforce capacity. Keep the one-person definition unchanged until a live test establishes the behavior.

### Optional observation points on build 26953348

These offsets are local interpretations of the pinned executable. Recheck them after updates. Family mode observes the instruction at RVA 0x86F017, site 2, the order routine and the prerequisite. At an order, compare the occupant list (+0x4A8 to +0x4B0) with each rider's vehicle (+0x60), linked adult (+0xC8) and owned vehicle (+0x688). The first three possible dependent slots at adult +0xB0 are supplementary and require a matching back pointer. The relationship is inferred. Check ages and the citizen panels. A linked adult need not be a biological parent.

The boarding observation has no school or age filter. The school prerequisite sample does. Follow-up reads compare provisional building pointers (+0x58), destination (+0x690), numeric type (building +0x318 then +0x368) and education (+0xA8). Treat these as leads for checking actual activity. Samples can miss transitions. A zero or absent match is inconclusive.

Trip mode observes the same orders and three candidate sites as the active filter. It reads the reverse connection separately and waits for a remote current lot before enabling enforcement. The test modes sample tracked lots roughly once per second. Labels are local to the session, with at most 64 positive labels. Zero is untracked. A changed type or reservation invalidates the association. Address reuse, missed transitions, resets and stock fallback can confound interpretation. Do not reload during a trace. Output caps can hide later orders. See [observations](test_results.md#single-seat-and-return-experiments).

Family mode also assigns each sampled order a number and follows changes in the owner's provisional building field until the next order, loss of vehicle association or eight reports. It compares linked dependents at each observed entry. A positive wheel marker means the building definition header contains the installed asset stem `co_ferris_wheel`. A missing marker cannot exclude a visit. The installed `media_soviet/buildings_types/co_ferris_wheel.ini` identifies an attraction with ten jobs and seasonal closure below 7 degrees. Verify operating status in the panel. Presence at a building can include employment.

## Parking access

**Not supported by the reviewed public interface.** On 1.2.0.9, Steam build 26953348, the eight base `media_soviet/buildings_types` definitions declaring `$TYPE_PARKING` are muddy_parking, parking_small, parking_medium, parking_big and four parkingoptimized variants. The six `$VEHICLE_PARKING_PERSONAL` entries in parking_small describe positions and directions. No vehicle allowlist appeared in these definitions. The installed `scripts/SOVIETInstructions.txt` identifies building type 38, personal road parking station type 100 and parking connection ID and distance queries. No documented veto for automatic model selection was found. See also the [official parking overview](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Parking). Changing geometry alone has no demonstrated filtering effect.

**Local executable analysis and live evidence.** The following RVAs apply only to the pinned executable. Each redirect resumes at the existing loop increment. Stock eligibility, capacity and ranking continue for remaining candidates. No reservations are deleted.

| Decision | Check and rejection target | Context |
| --- | --- | --- |
| Dealer home search | 0x1E2E8E to 0x1E2FD1 | Only return address 0x1E3B73. Saved incoming R14 at frame +0x90 identifies the offered vehicle. R13 is the lot. Validate the current dealer against RDI. The later assignment writes vehicle +0x4F8 at 0x1E3C7E and citizen +0x688 at 0x1E3D3C. |
| Early destination searches | Existing sites 1 and 3 | Substitute the access predicate for distance in rack mode. Keep ordinary lots and protected home returns available. |
| Final parking ranking | 0x873576 to 0x87361D | The routine at 0x8734B0 iterates walking links of stride 0xF0. RDX is the lot. Occupancy and a link value enter its score. The caller return address at RSP +0x18 distinguishes 0x86F116 (vehicle through R15) and 0x873D57 (owner at RBP). |

There are four hardware breakpoint slots. In parking mode the second slot covers final ranking instead of early education selection. A household might therefore choose a destination and later lack an eligible lot. The other dealer-search caller is left untouched. Missing context retains stock behavior. The two parking lists at +0xC70 and +0xC88 are sampled roughly once per second after the selected lot is encountered. Current and reserved flags are independent pointer comparisons. Samples may miss transitions. A verified redirect counts a branch change, never a unique prevented trip.

## Combined filtering on 1.2.0.9

**Practically confirmed on Steam build 26953348.** Follow lot +0x318 to the definition. Check type 38 at +0x368 and read a terminated identifier within the first 128 bytes. Only the exact value `1900120120/soviet_bicycle_rack` selects a rack. Stock lots 25, 33 and 42 all returned `parking_small`. The synthetic WIP number has no Steam ownership claim.

The local generator uses installed buildings_types/parking_small.ini, bbox and fire data, buildings/parking_small.nmf, parking.mtl and editor/tool_parking_small.png. It replaces the stock name token 6017 with NAME_STR, keeps TYPE_PARKING and all six spaces, and registers OBJECT_BUILDING in a separate building item. Render directives follow the installed dlc3/buildings/h_dealer example. Workshop item layout was compared with installed item 1866638743. No DLC model is copied.

Combined mode applies both predicates at early sites 1 and 3. At final ranking it looks up the candidate in the current lot's directional table (vehicle +0x4F0, table +0xCC0 to +0xCC8, stride 0x78, target +8, metres +0x70). Only finite bicycle distances above 1200 are excluded. A match with the reserved pointer at vehicle +0x4F8 protects a return. Unknown home context preserves stock selection. Missing distance leaves range unrestricted. A logged final distance of -1 includes unmeasured cars. Dealer allocation applies access alone. Identity is read again for each decision even after logging limits. Up to 64 rack instances are sampled for occupancy.

**Further investigation required.** Exercise missing links, no alternatives, the second dispatch caller, manual purchase, transfers and relocation. The helper cannot enforce policy while detached. See the combined test record for measured coverage.

## Dealer stock selection on Steam build 26953348

The installed buildings_types/cardealer.ini uses TYPE_CAR_DEALER, STORAGE RESOURCE_TRANSPORT_VEHICLES 5, WORKERS_NEEDED 15 and WORKING_VEHICLES_NEEDED 10. The fixture retains stock parking, storage and connections. The generator replaces NAME 2043 with NAME_STR, copies the cardealer model, standard and emissive materials, bounds, fire data and editor icon, and registers a separate local building. The exact runtime identifier is `1900120121/soviet_bicycle_dealer`.

Local executable inspection and live traces confirm the offer loop. At RVA 0x1E3B2F the game is about to select a vehicle into R14. Validate the R13 vector bounds, R9/R10 index, RCX entry, empty R14 and vehicle reservation matching RSI. Resolve dealer and model identifiers using bounded terminated reads. For an incompatible model at the registered dealer, resume the existing increment at 0x1E3B12. Missing context retains stock offer selection. The separate home candidate check can still reject the sale when identity is readable.

For a retained offer, slot 3 watches home allocation and slot 0 watches the common exit at 0x1E3E18. Restore early site 1 and offer selection on exit. Final ranking and early site 3 remain armed. The executable hash and instruction checks gate attachment. Repeated skips are counted and sample output is bounded. An incompatible vehicle can still generate frequent debugger events. No purchase dialog, cargo delivery or inventory mutation is implemented.

## Purchase list discovery

**Confirmed on 1.2.0.9, Steam build 26953348.** Local observation of the registered vehicle definition during catalog rebuilding led to the year read at RVA 0x3FD08C. Inspection of the installed executable with MSVC dumpbin identified the earlier candidate check at 0x3FD006 and the stock advance at 0x3FD5CF. The catalog ran on a different thread from the window owner. The prototype checks signatures and validates R14 against the saved building pointer, its ID and definition, and RSI against the vehicle vector bounds and stride 0xA0C8. Model identity is read at RSI + 0x200. Unknown context preserves stock behavior. The exact dealer and model rule is shared with citizen handover. Eligible bicycles continue through stock checks. No global vehicle definition or payment code changes.

See [live results](test_results.md#dealer-purchase-catalog). A stale list survived sorting. Reopening rebuilt it. A separate payment check remains unverified.

## Concurrent catalog and trips

**Confirmed in one game process on 1.2.0.9, Steam build 26953348.** Bounded first-hit records associate each observed site with its thread. Two attachments confirmed the split between simulation and catalog work. The previous all-thread catalog experiment is no longer needed for ordinary shopping. The runtime uses EnumWindows and GetWindowThreadProcessId to resolve ownership on attachment. Only one visible unowned window thread is accepted. The binary hash and both sets of instruction checks are required. See [architecture](architecture.md#unified-session) and [observations](test_results.md#unified-session). The test establishes concurrent operation on this setup. Thread assignment is not a documented game guarantee.

## Reproducing the speed test

Use the installed 1.2.0.9 media_soviet/scripts/SOVIETInstructions.txt as the API reference and the campaign scripts as syntax examples. The measurement uses Vehicle.GetDataByIndex, sIdent and vPosition.x/z, Script_GetTime and Script_GetGameTime. Log_PrintInfo requires scalar variables for struct fields. See also the [community scripting guide](https://steamcommunity.com/sharedfiles/filedetails/?id=2979375336). The [observations](test_results.md#matched-depot-speed-test) supersede earlier single-model coverage for the optional test fixture.

1. With the existing local 22 km/h draft present, run tools/Build-SpeedTest.ps1 -GameRoot <installation-directory> in PowerShell. It refuses collisions and stages two local folders in out. Copy 1900120122 (script) and 1900120123 (vehicle) into media_soviet/workshop_wip only if absent. Never publish synthetic IDs or commit generated assets. Reload a disposable save. To roll back, return to a checkpoint without these objects and move only those two drafts outside WIP while the game is closed.
2. In an empty Inkershta road depot purchase the passenger carriage (DLC3_h_bus1), personal_f126, the 30 and the 22 in order. Send them to the same other depot. Repeat with free bays at fast speed. The local slots were 56–59 and 60–63. Confirm the SB_V model codes 1, 95, 30 and 22 before interpreting results. Slots are local indices and may change. Adjust the script bounds and analyzer keys for other saves. The optional person scan is disabled by default and its bounds are specific to this map.
3. Start Bicycle speed measurement in Settings → Scripts at departure. Keep one speed throughout. Each run stops after 125 samples with 0.5 s sleeps. Repeat for later departures as needed. The measured runs used separate four-slot windows with 100 or 125 samples. The packaged eight-slot preset combines the windows and has not been timed separately.
4. Before restarting the game run node tools/measure-speed.mjs "<installation-directory>/log.html" --depot. Keep logs local. Complete SB_BEGIN to SB_END blocks only. Gate timing interpolates x crossings at -3545 and -3485 near z 2567 and 2535. Both gates must be in one block. Adapt these map-specific gates if relocating. For the reported results use only V56–V63 crossing in increasing x. The other summary pools moving intervals by model and clock ratio. It excludes the first interval of each motion sequence, stationary samples, large jumps and people within three map units of logged vehicles. It cannot certify walking or replace the gate result.

## 5 kW drive experiment

Use the local 22 km/h bicycle as the donor. Run `./tools/Build-DriveTest.ps1 -GameRoot "D:\SteamLibrary\steamapps\common\SovietRepublic" -Install` once. Without the switch this stages only. The builder refuses existing outputs. Keep the synthetic WIP 1900120124 private. Both variants use 5 kW, 22 km/h, 0.02 t, one seat and personal road classification. Wire adds the two exact $PARTICLE_MOVEMENT train_eletric lines from vehicles/bust_skd_14Tr/script.ini. The spelling in the installed vehicle differs from the [vehicle guide](https://steamcommunity.com/sharedfiles/filedetails/?id=1861143159). Do not infer the power source from the instrument panel alone.

For a single snapshot, substitute mod/speed/BicycleDrive.txt for BicycleSpeed.txt in the local measurement draft 1900120122 after backing it up. Run Bicycle speed measurement in Settings → Scripts. Restore the original measurement script afterwards. Each DRIVE_V row between DRIVE_BEGIN and DRIVE_END spans ten scalar log entries. Read them as slot, variant (1 Wire, 2 Control, 3 original 22), engine power, electric flag, fuel capacity, current fuel, x, z, owner ID and station target ID. These fields come from media_soviet/scripts/SOVIETInstructions.txt. The snapshot scans at most 128 slots. Keep log.html local. Use a standard depot and ordinary dealer with the optional native filter off. The experimental IDs are intentionally outside the registered bicycle list. To roll back, load a pre-test save and move only the experimental draft out of WIP with the game closed.

## Fuel overrides on private road vehicles

**Practically tested on 1.2.0.9, Steam build 26953348.** The installed media_soviet/dlc5/vehicles/part_proton_block_a/script.ini uses $FUEL_CAPACITY 210 and $FUEL_CONSUMPTION_PER_SECOND 3.90 on VEHICLETYPE_CONTAINER. These are the source of the directive names. The smaller road vehicle values in [the results](test_results.md) are experimental. A positive rate paired with capacity changed both reported capacity and depletion. The internal rule for selecting defaults is unknown.

1. Keep the Control draft from the drive experiment. Run `./tools/Build-DriveTest.ps1 -GameRoot "D:\SteamLibrary\steamapps\common\SovietRepublic" -Fuel -Install` once for private draft 1900120125. All variants retain $MOVEMENT_CONSPUMPTION 0. Use a disposable save without the optional native filter. Buy one of each Bike5 road depot entry and transfer the group between empty depots.
2. Back up BicycleSpeed.txt in measurement draft 1900120122. Temporarily replace its content with mod/speed/BicycleFuel.txt. Start Bicycle speed measurement in Settings → Scripts. Repeat for the refill and return legs. Restore the backup after measurement. Never publish the drafts. For removal load a pre-test checkpoint and close the game before moving the extra draft outside WIP.
3. Read local log.html between F5_BEGIN and F5_END. Each of 45 samples logs F5_T and script game time followed by F5_V rows for matching vehicles in slots 0–127. Each row gives slot, model code, fType_FuelCapacity × 1000, fFuel_Current × 1000, x and z. Model codes 1–5 mean Control, Tank, Zero, Both and Low respectively. Scaling before logging preserves two decimal places in litre equivalents. Script_Sleep requires a float (1.0). Use logged time differences because the simulation speed changes sampling intervals. Compare moving intervals separately from refills and queues. The script only reads vehicle data and ends automatically.

## Minimum fuel comparison

Use `-Minimum -Install` in place of `-Fuel -Install` to build the separate local WIP 1900120126. Retain the previous Low model as the reference. Load speedfleet with all test drafts enabled. Buy MinA, MinB, MinC, MinD and Low at the empty Inkershta depot. Transfer them together to depot 4 by the river. Capture before departure, through the refuelling detour and after arrival. Once all vehicles are parked, send them back together without intervening in their fuel levels. Keep logs and saves local.

The same BicycleFuel.txt reader assigns codes 6–9 to MinA–MinD. **For these four codes only**, current fuel uses a second factor of 1000 before printing (mL equivalents, resolution 0.01 mL). Capacity stays in L equivalents for every code. Low (5) still reports current fuel in L equivalents. Check positions to confirm movement. Split at upward jumps and compare complete legs without a refill. A constant reading is evidence of no measurable draw during that window. It cannot establish how the simulation rounds each step.

## MinC private ownership and persistence

Load the disposable minfuel checkpoint. Keep the optional native filter off. At the Přemo dealer buy four Bike5 MinC vehicles (WIP 1900120126). Leave the existing depot vehicle parked as a reference. Use the same backup and restore procedure as the fuel comparison, substituting mod/speed/BicyclePrivate.txt in WIP 1900120122. No ongoing script is required to drive the vehicles.

The reader checks the first 128 slots for the exact MinC identifier. MC_BEGIN and MC_END delimit one invocation. MC_DATE carries the zero-based day of year and year from Date_GetCurrentDate_D365Y. MC_T is Script_GetGameTime. Each MC_V row contains slot, nPersonalCar_OwnerID, nWorkers, nBuilding_CurrentID, fFuel_Current scaled twice by 1000, x and z. See the installed media_soviet/scripts/SOVIETInstructions.txt. The short acquisition runs used 60 samples with 2.0 sleeps before date output was added. For the extended run use the shipped settings. Wait for the script to finish before saving. Keep the log local.

Run `node tools/measure-private.mjs "<installation-directory>/log.html"` before reloading or quitting. Check for incomplete blocks and missing rows. Compare owner, fuel and location manually on both sides of reload because slot numbers can change. The analyzer counts a departure when a vehicle with the same assigned owner moves from a building to building ID -1 with positive nWorkers. It sums straight segments over one map unit only between adjacent occupied samples with the same owner. Neither the sum nor the number of intervals is a trip count. Missing or sparse samples can hide stops. Building IDs alone cannot prove the purpose of travel.

Add `--intervals` after the log path to print run, slot, start time, end time, horizontal displacement and map metres per game second for each qualifying positive-duration interval. Keep the game speed fixed within a comparison window. Use the measured game clock multiplier to convert to real seconds. Treat distinct owner IDs as diagnostic values only. IDs changed even while a vehicle stayed parked.

For a location check after the run, substitute mod/speed/BicycleStations.txt in the same measurement draft and run it once while paused. Restore BicycleSpeed.txt immediately afterwards. The script reads up to 512 building slots using Building_GetNumberOfBuildings and Building.GetDataByIndex. Each MC_SITE record gives the valid index, nType (34 gas station or 38 parking per the installed SOVIETInstructions.txt), vPosition.x and vPosition.z. Compare these with the fuel change coordinates reported by the analyzer. A sampled approach and departure near a station can support a refill inference even if the script misses the stop.

## Pace and small tank experiments

Build 26953348 (1.2.0.9). Run tools/Build-DriveTest.ps1 with -GameRoot pointing to the installation and -Install once with -Scale (local WIP 1900120127), then separately with -Micro (1900120128). Keep the existing MinC reference. These are isolated drafts, outside the native bicycle filter. Keep both drafts for saves containing them. For rollback, load a pre-test save such as speedmix and move only the two new drafts outside WIP while the game is closed.

Use a disposable copy with eight free bays at both Inkershta depots 14 and 17. The old speedfleet baseline now contains the second test group. Create a fresh baseline with Save As before using it again. The earlier speedmix save predates both batches in the original speedfleet test. Verify the selected save name and script panel visually before each run.

1. In depot 14 purchase Pace45, Pace40, Pace35, MinC and Tank3 through Tank6. Select the whole depot transfer to 17 near the river. Use normal speed outbound and fast on return. Wait for all vehicles to park before reversing.
2. On a clean copy, buy For T (dollars), Pace40, Pace35 and Micro6 through Micro9 (roubles). Dispatch the passenger carriage separately behind them. Return all eight together. An exploratory Scenario_AddRoadVehicleToBuilding call did not populate this depot. Use the purchase window.
3. For each leg substitute mod/speed/BicycleScale.txt in the measurement WIP as above. Start Bicycle speed measurement in the Scripts panel. Repeat if necessary until all vehicles have returned. Restore BicycleSpeed.txt and verify the hash. Run `node tools/measure-scale.mjs "<installation-directory>/log.html"` locally.

SC_T contains wall and game seconds. SC_V contains model code, slot, building ID, x, z, capacity and fill in parts per million. Codes 3–6 are Tank, 16–19 are Micro6–9, 22 is MinC, 35–45 are Pace, 50 is For T and 90 the carriage. Capacity is logged in mL equivalents except for Micro (µL). Fill is fFuel_Current divided by fType_FuelCapacity times one million for positive capacity. The reader samples slots 56–79. Adjust bounds if necessary.

Output gives code, slot, rows, first and last building, rounded sampled distance, gate and peak speeds in map metres per wall second, capacity in mL, then first, minimum, maximum and last fill. Gates interpolate crossings of z=2540 and 2440 on the straight near x=−3628 to −3645. A dash means no unique valid pair. Peak is the best displacement over four consecutive intervals with road endpoints (about two seconds). Inspect tracks for traffic, changes in game speed and missing rows. Compare gates only within a fixed speed setting. Never concatenate samples across blocks.

## Private vehicles and pedestrian routing

**Documented, not tested with a hybrid.** The [official footpath wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Footpaths) describes surface-dependent walking and exceptions for emergency vehicles. The installed vehicles/z_ambulance_skd_1202 and vehicles/firetruck_imf_2200d use VEHICLETYPE_ROAD and dedicated SKILL_AMBULANCE and SKILL_FIRETRUCK directives. SOVIETInstructions.txt assigns their skill IDs 30 and 31, versus 33 for personal cars. Its walking-building distance queries describe building connections. They do not assign a vehicle to a footpath.

**Unsupported through the reviewed interfaces.** No independent private vehicle switch for footpath access or lateral lane placement was found in the installed script API, the [vehicle guide](https://steamcommunity.com/sharedfiles/filedetails/?id=1861143159) or the base and DLC3 vehicle directives reviewed. A mesh offset alone would leave routing and following behaviour unverified. No emergency skill was applied to the bicycle.

**Further investigation required.** Test an isolated parallel road with parking at both ends within walking distance of destinations. Physically separating the road network could limit interference. Test delivery, refuelling and access by ordinary cars before treating it as bicycle-only. Measure blocked time and completed citizen trips over 1.2 km before deciding on a new network.

### PathTest reproduction (1.2.0.9, Steam build 26953348)

Run `./tools/Build-PathTest.ps1 -GameRoot $root -Install` once with the local Micro6 draft from `Build-DriveTest.ps1 -Micro -Install` already present. The builder refuses existing outputs. It creates private WIP 1900120129 using the same single-seat 22 km/h, 5 kW road vehicle for all eight entries. Keep the donor assets, owner and test saves local. Reload a disposable save before searching for PathTest.

| Symbol | Directive | Installed script skill ID |
|---|---|---|
| P | $SKILL_PERSONAL 1 | 33 |
| A | $SKILL_AMBULANCE 1 | 30 |
| F | $SKILL_FIRETRUCK 6 | 31 |
| C | $SKILL_POLICECAR 1 | 36 |

P and A are controls. PA, AP, PF, FP, PC and CP specify both skills in the indicated order. Values follow installed vehicle definitions. The three nSkill slots in media_soviet/scripts/SOVIETInstructions.txt allow checking what the game retained. A skill alone does not establish routing permission.

Use two empty depots on disconnected roads linked by one pedestrian path. Check depot transfer separately from private ownership. Put a dealer on the isolated side and free residential parking on the main side. Compare equivalent dealer stock with a road connection. Check actual travel and owner retention separately from list visibility. An emergency dispatch to a footpath-only destination would be a stronger positive control than a depot order.

Temporarily use mod/speed/BicyclePath.txt as BicycleSpeed.txt in the local 1900120122 diagnostic draft. Back up the original first and restore after the run. The script reads up to 160 slots for 30 samples spaced by two-second sleeps. Run `node tools/measure-path.mjs "$root/log.html" --all` before restarting the game. Omit --all for state changes only. Fields include slot, three skills, owner, workers, current building, station target and X/Z. A station target may be unset for private trips. Keep raw logs local.

### Fire service coverage and dispatch (1.2.0.9, Steam build 26953348)

Use a separate test copy. Replace BicycleSpeed.txt temporarily in local diagnostic WIP 1900120122 with either of the following read-only scripts. Restore the original when done.

* DispatchSites.txt reads the fire setting, up to 160 buildings and the first 160 entries of each fire station's target list. SITE columns give index, type, worker count, X and Z. COVER gives station index, total count and listed building indices. The lookup and enumeration share a critical section as required by the installed API.
* DispatchTrack.txt samples up to 160 vehicle slots with primary fire truck or ladder skill (31 or 32) for 180 iterations with 0.5 s sleeps. Identify the correct vehicle by home building. A depot test vehicle can also match. Output includes game time, current building, home, station target and X/Z. A station target of -1 can occur during dispatch.
* Run `node tools/measure-dispatch.mjs "$root/log.html"` before restarting. Add --all to include stationary samples. Read the most recent site survey only against tracks from the same layout. Use the actual timestamps and check for gaps.

Local sources under media_soviet include scripts/SOVIETInstructions.txt, scenarios/campaign2/fire/fire_script.txt (Building_GetTargetNumForFirestations and Building_GetPathsBuildingIndex) and scenarios/campaign1/emergency/emergency_script.txt (Building_StartFire and bFireEnabled). In the disposable copy only, the local test variant checked index, residential type, zero workers and coordinates before requesting a simulated fire. Verify vacancy separately in the UI. No trigger is included in either repository script. A request alone does not establish a fire. Check the fire flag, travel, arrival and return independently.

### Dealer and parking connectivity (1.2.0.9, Steam build 26953348)

Temporarily use mod/speed/ParkingAccess.txt in the local diagnostic draft as described under PathTest. Run once paused, advance the simulation, pause and repeat. Restore the original script. Run `node tools/measure-parking-access.mjs "$root/log.html"` before restarting. Check for an ended run and partial lists. The probe reads up to 160 buildings, 160 entries per list and 512 fragments per network. It makes no vehicle or building changes.

The installed media_soviet/scripts/SOVIETInstructions.txt defines these separate queries.

* SITE gives building index, type and nParkingBuildingNum. PARK uses Building_ParkingBuilding_GetID and Building_ParkingBuilding_GetDistance. Entries include dealers (41) as well as lots (38). Count targets by type.
* WALK uses Building_WalkingBuilding_GetID and Building_WalkingBuilding_GetDistance for dealers and parking lots. Both list outputs give source, target and distance in metres.
* EDGE uses Road_GetNumberOfFragments and Road.GetDataByIndex for finished road (0) and pedestrian (1) fragments with a building endpoint. Read both hub building indices and fLength. A fragment length is distinct from a list distance.

**Unsupported through the inspected script API.** Building_GetTargetNumForFirestations enumerates service targets. It takes no vehicle identity. Vehicle.GetDataByIndex exposes nSkill and nPersonalCar_OwnerID for inspection. No reviewed instruction adds an accessible parking destination for one model or asks the personal car router to use a pedestrian approach. The current parking filter can reject existing candidates only. Adding a missing candidate alone would leave route execution and the return trip unverified.

**Practically tested and confirmed.** The parkpair survey found bidirectional walking access between lots without a corresponding parking connection. See the paired lot results in test_results.md.

**Further investigation required.** Keep the personal-only model. A separate road serving both lots and the dealer could preserve private routing while avoiding through traffic on the main network. Test actual allocation, ownership, outbound travel and return before adopting this layout. A disconnected road still needs a way to supply the dealer.

### Bicycle roads and integrated lanes (1.2.0.9, Steam build 26953348)

**Practically checked in installed files.** All relative paths below start at media_soviet. The only INI found directly in paths was pathtypes.ini. Its two $TYPE blocks, road1 and road1lines, use WIDTH 7, TILESIZE 25, MATERIAL and terrain flattening fields. The file also has $DISTANCEYOFFSET. Neither block declares lane permissions, traffic classes or menu registration. Whether this file is still used at runtime is unknown. The 46 installed Workshop manifests under steamapps/workshop/content/784150 contained no road category. This sample cannot establish all possible Workshop formats.

scripts/SOVIETInstructions.txt provides Road.GetDataByIndex, Road_GetNumberOfFragments, Road_GetNumberOfBlueprints and point queries. Road fields include nLevel, nSubLevel, nOneWay, nType, fLength and endpoints. Road fragment collection indices (0 road, 1 pedestrian) and SOVIET_ROADTYPE constants (0 road, 4 pedestrian) are different namespaces. SOVIET_ROADTYPE_ROAD_SECONDARY is a named constant, not a documented custom lane. None of the reviewed calls registers a road type, sets lane eligibility or decides a route for a specific model.

**Documented, not tested in motion.** The [official traffic simulation guide](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Traffic_simulation) describes category restrictions and weight and speed signs. vehicles/personal_f126/script.ini and workshop_wip/1900120129/path_p/script.ini both specify $SKILL_PERSONAL 1. Their empty weights are 0.58 and 0.02 tonnes. The lowest numbered roadsign_weight material in signs is 5. This is asset evidence, not a live check of selectable thresholds. Neither a weight threshold nor a speed limit identifies a bicycle model. A no-personal-cars sign targets their shared category.

buildings_types/fence_gate.ini and busstop.ini use $CONNECTION_ROAD_ALLOWPASS. A [community explanation](https://steamcommunity.com/app/784150/discussions/0/1744520287977916897/) describes through travel. The installed examples offer no model whitelist. A gate could mark a boundary for our extension, but the directive by itself cannot establish bicycle exclusivity.

**Unsupported through reviewed standard interfaces.** No supported isolated registration of a buildable bicycle road or dedicated model-restricted lane was found. A painted shoulder alone provides no independent movement or passing logic. [TesmioLoader](https://github.com/MaxLegend/TesmioLoader/blob/master/README.md) lists infrastructure changes as a longer-term possibility. [Soviet Roads](https://steamcommunity.com/sharedfiles/filedetails/?id=3837020260) reports custom roads, lane behaviour and extra save data through native code. These are external precedents only. Neither establishes bicycle-specific permissions or compatibility with this project. Neither was installed.

**Technical hypothesis.** A disconnected stock road with bicycle-only inventory and destinations can isolate through traffic. This remains a layout convention. Direct purchases, a new road link or depot orders could introduce other vehicles. A connected cycle road needs model-aware routing before reservation and during replanning. The existing parking filter cannot stop a Fiat using a shortcut between ordinary lots. Prefer stable bicycle identifiers over weight or speed. An integrated lane also needs independent following, turns, merges and junction priority. Test a separate route first.

**Further investigation required.** In a copy of parkpair, use two ordinary lots with a short shortcut and a longer bypass within 1,200 m. Record unmodified route choices first. A future project-owned rule should admit only registered bicycles on the shortcut in both directions. Verify a Fiat takes the bypass, then remove the bypass in a disposable copy and verify the Fiat does not reserve an unreachable destination. Check actual tracks, returns, link removal, save/reload and behaviour without the extension. Test buses, freight, service and emergency vehicles separately before claiming exclusive use. A stock road reopens to general traffic without enforcement. Keep this failure mode explicit.

### Model-specific road comparison (1.2.0.9, Steam build 26953348)

**Implemented offline.** ParkingProbe.cpp route() returns a destination distance from the parking list. It does not expose a sequence of road fragments. RoadAccess.h uses the existing isBicycle exact model list. A marked fragment is excluded for all other identifiers, including unknown models. All ordinary roads retain their original eligibility in this comparison.

Run mod/speed/RoadSurvey.txt once in the paused local diagnostic draft as for ParkingAccess, then restore BicycleSpeed.txt. The installed scripts/SOVIETInstructions.txt Road API supplies fragment count, nOneWay, endpoint building indices, fLength and vHub0/vHub1 coordinates. Keep the survey and save local. In a Visual Studio developer shell with an existing out directory run:

```powershell
cl /nologo /W4 /EHsc /std:c++17 tools/RoadComparison.cpp /Foout/RoadComparison.obj /Feout/RoadComparison.exe
node tools/test-road-comparison.mjs ./out/RoadComparison.exe
node tools/road-survey.mjs "$root/log.html" | Set-Content out/road-survey.txt -Encoding ascii
if ($LASTEXITCODE -eq 0) { Get-Content out/road-survey.txt | ./out/RoadComparison.exe 25 33 317 }
```

The parser requires the latest snapshot to include all fragments in order and an end marker. Unfinished fragments and surveys above the 1,024 limit are unsupported. The comparison uses Dijkstra with length costs and exact matches on logged XYZ triples. Rounding can join unrelated endpoints or separate adjacent ones. Use both directions for nOneWay=0 and only vHub1 to vHub0 for nOneWay=2, based on the Inkershta control. Other codes remain excluded. Require a single surveyed two-way entrance per endpoint. Junction rules, signs, building traversal and travel time are outside this model. Fragment indices are local to the survey. Never reuse 317 without rechecking geometry.

**Further investigation required.** For live routing, first establish whether the game can select a different path for two vehicles travelling between the same lots. Observe a stock restriction and alternate path with actual vehicles. Check route reuse in both request orders. A shared distance or cached route cannot encode differing access unless the game validates it per access class. Evaluate permissions before reservation and during replanning. Preserve stock restrictions, keep the 1,200 m outbound rule separate and require legal return access even when exempt from range. Do not rewrite common parking lists. The reviewed scripting API does not expose this per-fragment routing decision. No live enforcement has been implemented.

### Inkershta live branch observation (1.2.0.9, Steam build 26953348)

Run mod/speed/RouteTrack.txt in the isolated diagnostic WIP using the same backup and restore procedure as ParkingAccess. Run `node tools/measure-route.mjs "$root/log.html"` before restarting. Use only on the parkpair layout and derived copies. Check RoadSurvey coordinates after any rebuild. Fragment 307 is the long diagonal on the short branch and 317 is the adjacent 20 m connector. Restricting either can change access to the short branch. The other branch uses 315. This measurement is independent of RoadComparison and never sets a road direction, vehicle order or owner.

The script samples up to 160 slots for 180 iterations with 0.5 s sleeps. It selects primary personal skill 33, a nonnegative owner and positions with X at least -3800 and Z at most 3100. RT_V lists slot, model code, owner index, occupant count, current building and X/Z. RT_T gives script time. The parser shows occupied branch crossings and building observations for slots seen at 25. It groups by vehicle slot, owner and model within a run. RT_ROAD lists index, nOneWay, length, bFinished, bBlueprint, bConstructionActive, nLevel and both endpoint X/Z pairs for nearby roads among the first 1,024 fragments. RT_DISTANCE records parking list entries for 25 and 33 in either direction. Verify continuous samples separately if there are gaps or slot reuse. A short branch crossing does not identify the final destination. The initial baseline used the same sampler without the added one-way and parking distance reads.

The installed media_soviet/scripts/SOVIETInstructions.txt provides Road.GetDataByIndex, Building_ParkingBuilding_GetDistance and Vehicle.GetDataByIndex. Vehicle_Schedule_AddNewStop and Vehicle_Schedule_RemoveStop operate on schedules. No documented mechanism was found to supply a per-model road permission to the autonomous private router. No private schedule changes were attempted.

### One-way control (1.2.0.9, Steam build 26953348)

With the diagonal set towards lot 25 in routebase, RT_ROAD reported nOneWay=2 on 307. Its vHub1 joins 304, and vHub0 joins 317 towards 25. Only the distance from 25 to 33 increased. This identifies the permitted direction for this example. Do not infer the meaning of code 1 from this test.

Apply stock direction before checking allowsRoad. A bicycle-only marking may further restrict an allowed direction. It cannot grant access against a one-way rule. The offline comparator combines the two checks. A live implementation still needs a vehicle-specific decision during route search and cache reuse. Changing a shared one-way flag for each approaching vehicle would affect unrelated trips and cannot represent simultaneous permissions.

### Stock sign candidates (1.2.0.9, Steam build 26953348)

**Practically checked in the UI and files.** With complex traffic enabled, Roads/Vehicles > Place waypoint offers personal car, motor vehicle, bus, agricultural and freight restrictions, weight limits and speed signs. The weight tool initially showed 7 t and the minimum speed icon showed 40 km/h. The first three editor/sign_weight textures show 5, 7 and 9 t. The installed 22 and 30 km/h bicycles both declare $MOVEMENT_EMPTY_WEIGHT 0.02 and $SKILL_PERSONAL 1. The Fiat has the same skill and weighs 0.58 t. SOVIET_OBJECT_ROAD_SIGN is an object constant. No sign-specific model permission setter was found in scripts/SOVIETInstructions.txt.

**Documented, not verified for both models.** The [traffic simulation guide](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Traffic_simulation) describes a personal car category ban and minimum speed based on vehicle capability. The page carries a review notice. A 40 km/h minimum on a parallel main road could divert the two slow models while admitting the Fiat. It cannot reserve the parallel route for bicycles. A maximum speed limit can change travel cost but does not establish exclusive access. A personal car ban is expected to affect both models. None of the observed sign tools offers a model identifier.

### Interpreting sign approaches in routebase

The no-personal-cars sign split the 56 m link into fragments 315 and 380. Verify coordinates after placing a sign. Both fragments still report nOneWay=0. Neither the direction field nor the parking distance alone identifies the sign. Use the outer and junction position windows in measure-route.mjs to distinguish a reversal near the junction from a full crossing. A sequence of outer, junction, outer, short, P25 indicates a turnaround followed by the diagonal. Check raw positions when a window is skipped. A single sample near the junction does not prove a vehicle passed the sign.

Keep the one-way diagonal and complex traffic unchanged for a matched follow-up. Compare the same entrance with no ban and with a 40 km/h minimum. Require both a 22 km/h bicycle and a Fiat with the same origin and destination. Treat diversion and late U-turns separately. Check return access before testing a sign in the opposite direction because the diagonal is inbound only.

### Phase A private route pairs (1.2.0.9, Steam build 26953348)

Run mod/speed/PrivatePairs.txt as the isolated diagnostic script and use `node tools/private-pairs.mjs "$root/log.html"` before restarting. Unlike RouteTrack this includes all map positions for the first 160 vehicle slots. PAIR_V stores slot, model (1 Fiat, 2 bike 22, 3 bike 30), owner, occupants, current building, schedule length, first scheduled building if available and X/Z. Run only for a bounded diagnostic and keep logs local.

The analyzer requires an observed departure building, at least two occupied samples outside buildings and a different observed arrival building. A missing frame for a vehicle, owner change or model change breaks continuity. MATCH means both vehicle classes completed the same directed building pair within this run. Check the buildings against the parking survey. Branch windows are specific to Inkershta. No observed branch is inconclusive. A schedule target alone does not count as arrival.

The installed scripts/SOVIETInstructions.txt describes Vehicle_Schedule_StationGetBuildingID (21005), Vehicle_Schedule_StationIsWaypoint (21006), Vehicle_Schedule_AddNewStop (21007) and Vehicle_Schedule_RemoveStop (21008). The add operation takes a building and order. The reference does not document arbitrary road fragments as stops or guarantee that an autonomous private trip can accept a waypoint while keeping its destination reservation.

### Road waypoint identity and stop insertion

Run mod/speed/WaypointRead.txt once in the paused diagnostic draft. WP_ENTRY lists slot, first-stop waypoint flag, movement building ID, schedule building ID, current building, schedule length and owner. Both output variables start at -99 to distinguish an unchanged output from an explicit -1. Only nonempty schedules among the first 160 slots are inspected. Keep raw output local.

**Unsupported through the reviewed interface.** The installed reference describes HubWaypoint separately from the movement building. No instruction to copy a hub waypoint or insert one by road node was found. The two building getters supplied no reusable ID for the real road waypoint in hubtest. Never pass either sentinel as a destination. A building stop has passenger handling semantics and cannot be presumed to be a pass-through instruction. Keep the existing private destination and reservation untouched. The route comparator remains offline. Do not hard-code the test slot or lot IDs into a runtime rule.

### Phase A decision boundary (1.2.0.9, Steam build 26953348)

ParkingProbe.cpp route() reads a lot pair's distance. The candidate filters either preserve or reject a destination. They cannot select a different path to that same destination. The installed Vehicle and Road scripting interfaces expose schedule and map observations, but the reviewed declarations do not supply a vehicle-specific road expansion callback or a route replacement operation.

The [RML API 1 SDK](https://raw.githubusercontent.com/Ultimate-Universe/WRSR-RepublicModLoader/main/Source/docs/PLUGIN_SDK.md) explicitly leaves additional behavior to plugins. [TesmioLoader](https://github.com/MaxLegend/TesmioLoader) describes pathfinding changes as a long-term possibility. [Soviet Roads](https://steamcommunity.com/sharedfiles/filedetails/?id=3837020260) describes lane selection for buses. Lane selection on a road does not demonstrate control over which roads connect two lots. No external plugin was installed.

**Required for an engine integration, still unverified.** A usable decision must expose the requesting vehicle or access class, destination and directed candidate road before the route is committed. A class-specific denial must let the search continue over other roads. Apply the same rule to route reuse and replanning. Check legal access on the return trip independently. In a control with two legal routes, compare the same endpoints with Fiat-first and bicycle-first requests. With the bypass removed the Fiat must decline the trip before reservation. A changed schedule length or a different parking destination is insufficient evidence.
