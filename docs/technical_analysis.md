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

**Further investigation required.** Its effective private trip limit remains unverified. A 1.5 km routed distance from the departure parking lot is a candidate design rule. A radius around the citizen's home would constrain multi-stop outings differently. Confirm the intended reference point before implementing the limit. [Range test protocol](test_results.md#private-trip-distance-test)

**Not supported by the reviewed configuration and scripting interfaces.** No setting for a model-specific private trip limit was found in the stock definitions, local `paths/pathtypes.ini`, or installed scripting reference. The reference declares parking-distance queries and vehicle schedule operations, with no documented way to filter destinations in the citizen's automatic selection. Refueling search can redirect a vehicle already travelling and would couple the distance rule to fuel state. A strict bicycle-specific cap needs control of destination eligibility before departure. The Early Start private horse is worth comparing in-game because it shares `$SKILL_PERSONAL 1` and uses a distinct propulsion configuration.

## Native loader assessment

- **TesmioLoader - documented, but not tested.** The standalone launcher loads a native DLL into the game and supplies a plugin SDK. The upstream resource and deposit examples establish a plausible route for future custom resources. The Workshop lists TesmioLoader 0.4.6 for this exact game version. Use a matching release and verify plugin compatibility independently. The examples do not establish bicycle-specific fuel behavior. [Upstream](https://github.com/MaxLegend/TesmioLoader) | [0.4.6 Workshop release](https://steamcommunity.com/sharedfiles/filedetails/?id=3773169177)
- **Republic Mod Loader - documented, but not tested.** RML 1.0.1 documents native API 1, Tesmio API 3/4 compatibility and an exact-build symbol cache. Upstream explicitly tested that release against 1.1.1.9. Compatibility with local 1.2.0.9 and the required vehicle callbacks remains open. Loader compatibility does not guarantee that a plugin's engine targets match. [Upstream](https://github.com/Ultimate-Universe/WRSR-RepublicModLoader) - [SDK](https://github.com/Ultimate-Universe/WRSR-RepublicModLoader/blob/main/Source/docs/PLUGIN_SDK.md)

## Follow-on feasibility

| Request | Assessment |
| --- | --- |
| Vehicle-specific parking assignment | **Not supported** by the reviewed interface. Parking eligibility by citizen age, education and loyalty is documented. Model-based filters need separate evidence. |
| Bicycle-only dealers | **Technically suspected** as a stock-based workflow by supplying only bicycles to a standard dealer. Enforced vehicle filtering is **not supported** by the reviewed interface. |
| Reduced parking dimensions | **Technically suspected** through custom geometry and station placement. Vehicle bounding box, approach clearance and coexistence with ordinary cars require tests. |
| Animated rider | **Further investigation required.** Horse state animations and driver attachment provide local precedents. Neither establishes a pedal animation linked to road speed. |
| Bicycle production in existing vehicle plants | **Documented, but not tested.** Road vehicles use blueprints and vehicle production lines with costs derived from vehicle statistics. Confirm availability, input list and delivery to the dealer for this vehicle. |
| Additional vehicle production materials | **Further investigation required.** A factory consuming resources and a vehicle blueprint costing resources are distinct systems. Evidence is needed for overriding per-blueprint inputs. |
| Rubber as a trade resource | **Not supported** by the reviewed classic content interface. Loader resource examples make a prototype plausible. Check storage, transport, customs pricing, trade, and save migration before relying on it. |
| Alternative recipes in one building | **Not supported** as a documented player-selectable general recipe mechanism. Separate variants can represent alternate processes if stock building recipes suffice. |
| Separate cycleways | **Not supported** as a documented bicycle-specific routing network. A restricted road corridor could be explored, subject to verified access controls and normal road pathfinding. |

[Personal vehicle routing](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units) - [Dealer](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Car_dealer) - [Parking and production](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Question_and_answers) - [Vehicle costs](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Vehicles)
