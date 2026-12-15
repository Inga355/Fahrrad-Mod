# Test results

## Observed results

| Check | Evidence | Status |
| --- | --- | --- |
| Install identification | Steam manifest build 26953348 and existing game log v1.2.0.9 | Practically tested and confirmed |
| Local build | Builder generated the seven expected payload files from the installed Fiat 126 and the project script | Practically tested and confirmed |
| Workshop packaging | The game created and listed a private Test Bicycle WIP entry. The local payload and its registration directive were verified on disk. The registered vehicle appeared in the ruble road depot catalog and was purchased. | Practically tested and confirmed |
| Test save | The game confirmed creation of the local baseline Bicycle Fuel Test and the separate post-drive save Bicycle Fuel Result. The latter preserves the test roads, depots and both vehicles. Reload is pending. | Practically tested and confirmed |

## First in-game fuel comparison

**Practically tested and confirmed.** On game version 1.2.0.9, the 1980 test republic used Buildings + Vehicles energy management. The owner built a connected road depot network in Inkershta. Both vehicles were purchased at the same ruble depot, left empty, and sent on the same depot-to-depot transfer using the depot's change-workplace command. Fuel and odometer readings came from the vehicle panels at rest. The result was saved locally as **Bicycle Fuel Result** on 6 January 1980 in-game.

| Vehicle | Initial fuel | Final fuel | Fuel decrease | Displayed distance |
| --- | ---: | ---: | ---: | ---: |
| Test Bicycle | 17.68 L | 13.76 L | 3.92 L | 0.22 km |
| Stock F 126p | 17.68 L | 16.37 L | 1.31 L | 0.23 km |

Test Bicycle's catalog displayed 1930 onward and 18 km/h. The vehicle panel showed 0.02 t, 17 kW and capacity one. The stock F 126p showed 0.58 t, 17 kW, 95 km/h and capacity four. Both reached the destination depot. The prototype consumed about three times as much fuel on this short transfer. The route and rounded odometers characterize this run only. The test did not isolate the cause of the difference. A depot transfer confirms road movement and consumption. Citizen-owned trips, refueling behavior, the 1930 start, and reload remain pending.

## Empty-tank follow-up

**Practically tested and confirmed.** Starting from Bicycle Fuel Result in 1.2.0.9, Test Bicycle left the depot with 13.76 L and an odometer reading of 0.22 km. During the next depot transfer it reached 18 km/h. A later moving sample showed 17 km/h and 2.44 L, with the depot still listed as the destination. It stopped before completing the transfer with 0.00 L and about 1.04 km on the odometer. The vehicle panel reported that refueling was required and no stations were in range. The live game was paused, and the saved post-drive reference was retained.

**Further investigation required.** This run verifies fuel depletion and the stop condition without a reachable station. The exact station search or reservation threshold remains unverified.

## Refueling with a reachable station

**Practically tested and confirmed.** The owner added a road-connected, powered, stocked station on a spur in the Inkershta test republic. The station panel showed 14.00 t of fuel and 227 V before the visit. At normal simulation speed, Test Bicycle drove at 17 km/h with 0.00 L displayed and a refueling icon. Clicking the icon opened Inkershta Gas Station 2. At departure from the station on 27 January 1980, the vehicle panel showed 88.38 L and a depot destination. The next moving sample showed 85.48 L and the same depot destination.

This confirms station routing from an indicated empty tank, successful refueling, and resumption of the depot trip in this setup. The exact point at which the station was selected preceded this observation. A stock Fiat station visit, a controlled high-fuel approach to the same spur, and sustained full-tank behavior remain pending.

## Depot transfer with separate fuel variants

**Practically tested and confirmed.** In version 1.2.0.9 (Steam build 26953348), reloading the separate local **Bicycle Refuel** save restored the baseline Test Bicycle at the eastern depot with 81.38 L and approximately 1.96 km on its odometer. Both new WIP variants appeared in the depot catalog and were bought there. Both displayed 0.02 t, a maximum speed of 18 km/h and capacity for one passenger.

On 29 January 1980 in-game, both variants drove the east-to-southwest depot route at an indicated 17 km/h. Each reading below is from that vehicle's panel during the transfer. The vehicles departed separately, so the samples represent different points on the route.

| Variant | Power | Initial fuel | Moving sample | Fuel decrease | Sample odometer |
|---|---:|---:|---:|---:|---:|
| Test Bicycle No Consumption Entry | 17 kW | 17.68 L | 15.40 L | 2.28 L | ~0.13 km |
| Test Bicycle 1 kW | 1 kW | 1.04 L | 0.76 L | 0.28 L | ~0.29 km |

Both variants subsequently appeared in the southwest depot inventory alongside the baseline and the F 126p. The 1 kW variant displayed a refueling icon during the transfer with 0.52 L at approximately 0.54 km. Both variants refueled on the outbound leg and arrived with 85.10 L and 5.01 L respectively. These arrival readings are the starting values for the return leg. The outbound purchase-to-arrival readings include a refill and cannot be used to calculate consumption.

Reducing the configured power by a factor of 17 reduced the initial fuel volume by the same factor. The samples do not establish tank capacity, usable range or the station-search threshold. The reload check above covers the original prototype parked at a depot. Ownership, persistence in transit and restoration of the new variants need separate tests.

### Return trip after refueling

**Practically tested and confirmed.** The three bicycle definitions were transferred from the southwest depot to the eastern depot on 2–4 February 1980. The direct depot route is approximately 0.45 km based on the baseline odometer. Fuel readings are from the parked vehicles before departure and after arrival. Intermediate readings declined, and no additional refill was observed on the return trip.

| Vehicle | Fuel at departure | Fuel at arrival | Fuel decrease |
|---|---:|---:|---:|
| Test Bicycle, 17 kW, consumption entry set to zero | 73.86 L | 66.41 L | 7.45 L |
| Test Bicycle No Consumption Entry, 17 kW | 85.10 L | 77.46 L | 7.64 L |
| Test Bicycle 1 kW, consumption entry set to zero | 5.01 L | 4.56 L | 0.45 L |

Omitting the entry left consumption in the same range as the baseline. The 1 kW variant used roughly one seventeenth as many litres, while both variants used about 9% of the fuel they had at departure. The results are from one transfer with sequential departures and different initial fill levels. They do not measure maximum range or isolate the effect of moving time.

## Zero-power road vehicle

**Practically tested and confirmed.** In version 1.2.0.9 (Steam build 26953348), with Buildings + Vehicles energy management, the local WIP item loaded `test_bicycle_0kw`. The definition changes only the display name and `$MOVEMENT_POWER_KW` from 17 to 0. It retains `$SKILL_PERSONAL 1`, `$MOVEMENT_CONSPUMPTION 0` and the configured maximum of 18 km/h.

The depot catalog listed **Test Bicycle 0 kW** as available from 1930 onward. After purchase in the separate local **Bicycle Zero Power** save, the instrument panel showed 500 V and 0 kW where the positive-power variant had a fuel gauge. The vehicle started from rest and reached an indicated 14 km/h at 0.30 km. It completed the transfer from the eastern depot to the southwest depot on ordinary roads, with approximately 0.45 km on the odometer. On the return trip it reached an indicated 17 km/h and completed the round trip with approximately 0.9 km on the odometer. No station destination or refueling icon was observed during the sampled drives. The result was saved locally on 9 February 1980 in-game.

Reloading **Bicycle Zero Power** restored the parked 0 kW vehicle with the same odometer reading and gauges.

**Further investigation required.** The instrument panel shows electric-style gauges. Its readings alone cannot establish the underlying propulsion mode, resource accounting or operation without an electrical supply under other conditions. Recurring private trips, travel on grades, sound and exhaust checks, and longer runs are pending.

## Dealer allocation and private trips

**Practically tested and confirmed.** In version 1.2.0.9 (Steam build 26953348), the owner set up a stock car dealer, a residential block and a medium parking lot in Přemo, plus a staffed and stocked small shopping centre with a small parking lot in Inkershta. With Workshop objects enabled, the dealer catalog accepted a fresh Test Bicycle 0 kW into its sale inventory. On 12 February 1980 in-game, the dealer automatically assigned it to a Přemo resident. The vehicle and citizen panels both showed ownership. The occupied vehicle drove from the dealer toward the residential parking lot with an assigned home reservation, and its instrument panel showed 500 V and 0 kW.

The resident subsequently set out on an automatic shopping trip from the home lot. The citizen panel named the Inkershta shopping centre as the destination and the small parking lot as the next stop. The occupied bicycle reached an indicated 18 km/h on a straight section. The separate local **Bicycle Shopping** save captures the outbound trip in progress on 15 February 1980.

The last observed moving sample showed 11 km/h at an odometer reading of about 1.77 km, including the initial dealer trip. The citizen panel showed 3 h 52 min of a 4 h vehicle timer and 4 h 10 min of total travel. The next sample showed the resident at home and the bicycle parked in the reserved slot, with food and clothing still at 0% satisfaction. The shopping trip did not pass. Arrival at the shop parking lot and the return transition were not observed.

**Technically suspected.** The 4 h vehicle timer is consistent with the unsuccessful trip. The owner observed slow cornering and acceleration. A short repeat on a mostly straight road should test the shopping workflow with more travel-time margin. Keep the 0 kW and 18 km/h settings and place the destination lot approximately 600–800 m by road from the home lot, with the shop outside direct walking range. Time acceleration and cornering separately under matched occupancy, road geometry and conditions. [Citizens wiki](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units)

### Shorter route to the second shopping centre

**Practically tested and confirmed.** The owner added a second staffed, stocked Inkershta shopping centre and an adjacent stock small parking lot, including a pedestrian connection. Without manual vehicle routing, the same Přemo resident drove Test Bicycle 0 kW to the new lot. The lot listed the bicycle as incoming, then displayed it parked while the resident worked her shift at the shopping centre. Total travel time displayed at the start of the shift was 3 h. The odometer rose from approximately 3.04 km before departure to approximately 4.25 km at the end of the shift, a one-way difference of approximately 1.21 km.

After the shift, the resident chose the original Inkershta shopping centre and drove to its existing small parking lot. On 9 March 1980 in-game, the bicycle was parked there at approximately 5.0 km on the odometer, about 0.8 km from the workplace lot. The citizen panel showed her shopping, with food, meat and clothing satisfaction all above 100%. The next day, the resident got back into the bicycle and drove toward her reserved Přemo home lot. The vehicle displayed 500 V and 0 kW throughout the observed trips.

The separate local **Bicycle Short Trip** save captures the return trip on 11 March 1980 in-game, with approximately 5.19 km on the odometer. After loading it, the vehicle and citizen panels retained the owner, passenger, home lot reservation and destination. The bicycle resumed driving toward the home lot when the simulation was unpaused.

On 16 March the vehicle was still moving toward home with 3 h 52 min on the 4 h vehicle timer and 7 h 03 min on the total travel timer. At the next observation the bicycle was parked in its reserved space in Přemo, empty, at about 6.6 km on the odometer, and the citizen panel showed the owner at home. No refueling stop was observed during the outing. These samples confirm the homeward drive and final state. The exact transition into the parking space was between samples, so this run does not establish how the game handles the 4 h threshold or prove a fixed 1.5 km limit.

## Private trip distance test

**Practically tested and confirmed for destination choice and departure.** In version 1.2.0.9 (Steam build 26953348), the dealer assigned the 22 km/h, 0 kW variant to a Přemo resident, who reserved a slot in the medium home parking lot. Between 21 and 27 March 1980 in-game, she chose the original Inkershta shopping centre and drove toward its small parking lot without manual routing. The occupied vehicle reached an indicated 22 km/h and displayed 500 V and 0 kW. No refueling stop was observed. The odometer rose from about 0.25 km while parked at home to 1.94 km while still moving toward the shop, a difference of about 1.69 km. The earlier approximately 1.21 km run with the 18 km/h variant reached the second centre for work and is a separate observed case.

**Practically tested and confirmed for the observed outcome.** At the 1.94 km sample the citizen was still aboard, with 3 h 58 min on the 4 h vehicle timer and 4 h 17 min total travel. The next sample showed her at home, the vehicle stationary with no passenger, and food, meat and clothing still at 0% satisfaction. The trip did not satisfy the shopping needs. The transition was between samples and the odometer jumped to roughly 4.8 km. That reading was excluded from the leg estimate. The local **Bicycle Range Comparison** save captures the state after the run. The stock F 126p was also sold and confirmed in its owner's panel, but its owner lived in Inkershta and reserved the second small lot there. It did not provide a matched control for the Přemo route.

**Technically suspected.** The outcome is consistent with the earlier 18 km/h shopping attempt ending near the same vehicle timer threshold. A single trip does not identify the exact rule that resets the citizen or establish a hard distance limit. The 1.69 km reading measures distance already travelled on the road and does not measure a straight-line selection radius.

The owner accepted the observed range and time budget as sufficient to design the bicycle limit. Further baseline distance comparisons are deferred. Once a bicycle-specific rule is implemented, verify candidate selection on both sides of 1,200 m of routed road distance. Confirm that an ordinary F 126p can still select a destination outside the bicycle limit, a bicycle can select another eligible destination, and the original return-home behavior still works. Include a multi-stop trip to check that each leg is measured from the current lot.

## Stock private horse comparison

**Further investigation required.** Run this comparison in a separate Early Start sandbox dated 1930, with normal vehicle availability and vehicle energy management enabled. Use a stock horse dealer, an eligible resident, ordinary home and destination car parks, and a staffed workplace or stocked shop. Place a feeder on a connected spur and provision the horse dealer. Buy a stock single-rider horse into the dealer inventory. Observe citizen assignment, actual parking reservations and arrival, the stamina and supply displays, and any feeder detour. Keep a supplied control save and use a separate copy without a reachable feeder to test depletion and recovery. Confirm ordinary parking first to avoid confusing a parking restriction with a propulsion failure.

Use the same road, direction, surface, occupied state and traffic setup for the horse and the 0 kW bicycle. Record speed from a standing start, speed in a tight bend, and time to recover on the following straight. For passing, release the same faster follower with the same initial gap on a long two-way straight without junctions or signs restricting passing. Repeat with no oncoming traffic and with a timed opposing vehicle. Record whether the follower queues or passes, which lane it uses, and the distance before it pulls out. Repeat on a two-lane one-way road as a positive control for passing with a free lane. Record the lead vehicle's actual speed in each run, since a speed difference alone can change the outcome.

## Zero-power speed comparison

**Practically tested and confirmed for packaging and purchase.** On 1.2.0.9 (Steam build 26953348), the builder produced 22 and 25 km/h variants, both with 0 kW, 0.02 t empty weight and personal vehicle classification. After registering the folders next to the 18 km/h control and reloading, both variants appeared in the ruble road depot catalog with their respective speed limits and were purchased in Inkershta. The local **Bicycle Speed Depot** save contains all three speed variants in the same depot. **Bicycle Speed Test** preserves the separate populated setup for a later citizen trip comparison.

**Practically tested and confirmed for unloaded depot transfers.** All three moved from the same eastern depot to the same northeastern depot in Inkershta without an observed refueling stop. The vehicle panels displayed 500 V and 0 kW. The first straight gave point samples of 18, 19 and 20 km/h for the variants configured at 18, 22 and 25 km/h respectively. The 25 km/h variant also showed a 21 km/h moving sample and slowed to 9 km/h elsewhere on the route. The separate local **Bicycle Depot Comparison** save captures all three after arrival on 19 February 1980 in-game.

The readings were taken at nearby points, with discrete samples and departures at different times. Different odometer increments, roughly 0.8 to 0.9 km, make an end-to-end timing comparison unsuitable for isolating the speed cap. The run confirms that a higher configured cap can produce a higher indicated speed but does not establish exact acceleration to 15 km/h, minimum speed in one matched bend, or a useful travel-time gain for a citizen.

**Further investigation required.** In a separate test save, give each vehicle the same level road with a straight from rest, a tight bend and a second straight. Match road surface, direction, traffic, weather, simulation speed and passenger load. Measure time to a common speed such as 15 km/h, lowest indicated bend speed, time back to 15 km/h after the bend and total trip time. Compare the same physical points and repeat with an occupied vehicle after a depot transfer. Check the power display and watch for refueling detours. If the main loss is uphill, repeat on a slope with the documented hill settings as a separate experiment. Confirm any candidate on a citizen trip before selecting a default speed.

## Reproducible game test

Follow the [local packaging instructions](../README.md#build-and-load-locally). Start a new sandbox republic with fuel and vehicle availability enabled, realistic mode off for quick construction, and enough rubles and dollars for controls. Select 1930 with Early Start when available. Use a later start to exercise behavior if the 1930 start is unavailable, and record the date check as pending. Disable unrelated Workshop items where possible. Record game version, settings, WIP ID and the script variant. Save as `Soviet Bicycles PoC - Baseline`.

Build a staffed dealer and a residential lot with eligible residents. Use separate parking lots within walking distance of residences, a staffed workplace, and a stocked store. Design the settlement so the remote workplace and store are outside walking coverage of the residences but the parking lots are connected by a short road, ideally 0.6 to 1.5 km. Avoid alternative transit on the test route. Include a straight passing section and an intersection with a side road. Provide an operating fuel station for the positive control. Use a second sandbox save dated 1972 or later for the Fiat control if era restrictions prevent both vehicles from coexisting in the 1930 trial.

Record pass, fail or blocked with a screenshot or observed value and the save name. The first depot transfer above covers catalog purchase and fuel consumption on a short road trip. Run the remaining cases separately.

| Case | Action and acceptance evidence |
| --- | --- |
| Import and purchase | At the Eastern customs house, inspect the ruble personal vehicle catalog and buy Test Bicycle. Verify arrival and record availability, mass, speed and passenger capacity. Where available, repeat just before 1930 to check exclusion. |
| Dealer distribution | Stock the dealer with imported vehicles using vehicle transport or the available purchase flow. Check inventory decreases when an eligible citizen takes a vehicle. |
| Individual allocation | Verify the specific citizen and vehicle association in the panels. For a separate direct-assignment test, buy at a residential parking lot and set age, education and loyalty filters. Record whether the build offers picking a named citizen or only eligibility-based claiming. |
| Work and supply trips | Follow the owner until a shift and a shopping trip occur. Observe departure, destination and return. Check route feasibility and travel time when a trip fails. |
| Existing parking | Verify a regular slot is occupied at home and at a destination, then released after departure. |
| Fuel independence | With fuel enabled, log starting tank, ending tank, distance or trips, station visits and station deliveries for prototype and Fiat. Use repeated trips until the Fiat has measurably used fuel or refueled. Fork a save and disconnect station access. Repeat over at least one Fiat tank-equivalent distance and across reload. An unchanged rounded gauge alone is insufficient. If the game permits a legitimate empty-tank starting condition, test restart from empty to distinguish zero consumption from no tank requirement. |
| Motion, sound and exhaust | On level paved road, observe whether the vehicle reaches 18 km/h and moves off from rest. Compare audio and particles with the Fiat using equal camera distance and game settings. Record simulated emission impact separately if the game exposes a measurable signal. |
| Overtaking | Send a faster vehicle behind the prototype on a long straight where passing is permitted. Record pass or queue and the road type. Repeat with opposing traffic. |
| Intersections | Observe several crossings at the side road, including with conflicting traffic. Record yielding, blocking and queue recovery. |
| Opposing traffic | Run a faster vehicle in the opposite direction. Check lane use and recovery after any deferred pass. |
| Fleet effect | From the same baseline, compare 0, 1, 5 and 10 bicycles with fixed background traffic, topology and game speed. Record completed trips, peak queue length and trip time over identical simulation intervals. The placeholder uses the Fiat footprint, which limits conclusions about actual bicycle geometry. |
| Save and restore | Save to a new name with vehicles parked and in transit. Quit and reload with the same WIP ID. Verify ownership, position, fuel, and resumed trips. |

Use the [separate fuel variants](../README.md#build-the-fuel-test-variants) to reproduce the consumption-entry and low-power checks. Keep the baseline save and record which variant created each follow-up save.

## Live parking diagnostic

**Practically tested and confirmed.** On 10 December 2026, ParkingProbe observed SOVIET64.exe 1.2.0.9 (Steam 26953348) in Bicycle Range Comparison. A paused attach and detach produced zero candidates. Separate running samples gave the following counts. Six extra stock Fiats were purchased during the disposable session to increase coverage. No manual overwrite of the baseline was needed.

| Probe revision | Site 1 | Site 2 | Site 3 | Unresolved candidate reads | Site 2 prerequisite |
| --- | ---: | ---: | ---: | ---: | --- |
| Three sites | 15 | 0 | 171 | 0 | Unobserved |
| Added prerequisite | 18 | 0 | 354 | 0 | 17 skipped, zero passed |
| Added linked vehicle count | 12 | 0 | 396 | 0 | 14 skipped, zero passed, zero readable linked vehicle pointers |

Sites 1 and 3 both exposed the exact 22 km/h bicycle, the earlier 18 km/h variant and the stock F 126p. The trial comparison classified 28 to 33 at 1,042.68 m as within and 28 to 25 at 1,668.93 m as over for the selected bicycle. Both controls printed other-model. These values match the offline records. The engine can still reject entries such as dealer 31 after observation. Counts include repeated inspections. No destination choice was changed or final booking inferred.

A Fiat search from 25 showed candidate 28 at 1,668.93 m with possible_home 33. Current lot and the tentative home field can differ. The meaning of that field needs independent confirmation. The stop marker ended observation with Detached. A stale marker prevented startup. Malformed PID and duration 1801 returned exit code 2.

**Further investigation required.** In a separate copy, provide a working school within walking distance of a remote workplace parking lot, outside walking range of the home block. Arrange a commuting Fiat owner with a child aged 7–15 needing basic education. Compare a childless driver and, if possible, a bicycle owner. Record prerequisite passes, linked vehicle checks, resolved site 2 rows and visible trip purpose. A missing hit alone cannot exclude this path for single-seat vehicles.

### Education age check

**Practically tested and confirmed.** On build 26953348, 22–23 April 1980 in the test republic, the citizen panels showed an eight-year-old with education 1.03 and a 29-year-old parent owning an F 126p. During displayed school time the child was at home. The education probe recorded age 8.324, education 1.030, linked age 29.028, model personal_f126 and a taken early exit. Attribution uses matching panel values. No unique name or ID was collected.

Local disassembly shows the routine truncates education at RVA `0x869D1A`. For tier 1 it compares 15.0 against age. The observed carry flag at `0x869D31` selected the return path at `0x869CAD` before the parking search. This explains why this household cannot exercise site 2 at these values.

Across all households, 5 of 10 tier 1 checks exited at this branch. The downstream prerequisite skipped all 5 observations, with zero readable linked vehicle pointers. These aggregate counts cannot be paired by household. Site 2 had zero hits. Site 3 had 69 resolved inspections. Site 1 was disabled for this run. Both this run and a paused default-mode smoke test detached successfully. An unknown option returned 2.

**Further investigation required.** For a positive test select a child aged 7–14 with education below 1.00 and a parent driving to work near the remote school. Keep the school outside walking distance from home. This bypasses the observed tier 1 exit. Other prerequisites may still prevent a parking search. No evidence yet establishes whether a single-seat bicycle can enter this loop.

### Live education parking search

**Practically tested and confirmed.** Steam build 26953348, game 1.2.0.9, existing test republic, 10 December 2026. With new families, the second block initially reported 11 children lacking school access and zero car owners. Relaxing dealer eligibility to prefer graduates and allow occupancy below 75% resumed sales. An initial education run recorded 28 skipped prerequisites and no linked vehicles there. In the follow-up through 8 May 1980, four additional Fiats were bought on another lot with graduate preference temporarily relaxed and then restored. The qualifying household already had a Fiat before those purchases.

Run ParkingProbe with `--education` while residents make autonomous decisions. Look for matching age, level, linked age and vehicle across gate and candidate samples. One profile (age 9.739, education 0.205, linked age 27.691, personal_f126) appeared first with mode −1 and then 0. Mode 0 reached site 2. All five entries from lot 28 resolved.

| Candidate ID | Stored road distance (m) | Fiat classification |
| --- | ---: | --- |
| 38 | 30.63 | other-model |
| 31 | 186.74 | other-model |
| 39 | 449.66 | other-model |
| 33 | 1042.68 | other-model |
| 25 | 1668.93 | other-model |

The prerequisite passed once and skipped 42 times. Seven checks had a readable linked vehicle. Site 3 resolved 1,752 entries, including the 22 km/h bicycle on both sides of the threshold. Site 1 was disabled. The observer detached normally.

**Further investigation required.** These are candidate reads during education search. They establish neither final selection nor passenger boarding. Profile matching uses no unique IDs. A bicycle at site 2, actual rejection, fallback choice and unconditional return remain unverified.

### Active bicycle range filter

**Practically tested and confirmed.** On 10 December 2026, the optional Windows helper ran in the existing test republic on 1.2.0.9, Steam build 26953348. The first active run started on 8 May 1980. It verified the suspended instruction pointer at the game's next-candidate branch target once at site 1 and eight times at site 3. There were 103 and 1,821 candidate inspections respectively, with no unresolved reads. Site 2 had no hits in this run. Repeated inspections are possible. Nine redirects do not imply nine trips.

For the exact 22 km/h bicycle, both sites left 28 to 33 (1,042.68 m) under stock control and skipped 28 to 25 (1,668.93 m). The stock Fiat remained under game control on both links. The older 18 km/h bicycle also retained stock behavior. The first run detached before rebuilding with downstream observation. Selection reverted to stock during that gap.

The second run used Start-BicycleRange.ps1. The Fiat received orders from 28 to 25 despite the distance. Site 2 also processed that Fiat connection unchanged. In a bicycle search from 33 the helper skipped 39 (1,447.26 m) and 38 (1,680.59 m), preserved 28 and subsequently observed a bicycle order to reserved lot 28. The return was 1,042.68 m. The network changed during the experiment. Interpret distances per observation.

**Automated checks.** The standalone C++ test passed with MSVC x64. Cases cover the exact inclusive boundary, the next larger float, measured links, a long reserved return, missing IDs, nonfinite distances, the Fiat and the older bicycle. Invalid mode returned exit code 2.

**Further investigation required.** Confirm a bicycle return above 1,200 m in play, child boarding, the education branch with a bicycle, save/reload and large-city overhead. No claim of complete engine coverage. To reproduce a long return, arrange two consecutive short legs 28 to 33 to 25, then remove other needs and observe an order to 28. Alternatively start from a copy with the bicycle already at 25 and reserved at 28. Verify arrival in the vehicle panel. Repeat with the helper detached. Never overwrite the baseline.

**Final run totals.** At pause on 27 May 1980 the launcher detached cleanly. Sites 1, 2 and 3 recorded 160, 5 and 3,050 inspections respectively, with zero unresolved candidate reads and 1, 0 and 11 verified redirects. The selected model appeared again at lot 28 after the return order. Samples identify the model and lots, without individual tracking. Both runs together verified 21 redirects. A redirect confirms the changed instruction pointer. Other stock checks might independently have rejected the same candidate.

### Single-seat and return experiments

Game 1.2.0.9, Steam build 26953348, disposable comparison republic, 10 December 2026. Six additional single-seat 22 km/h bicycles were purchased on lot 38. Graduate eligibility was temporarily relaxed and restored. The vehicle panel showed capacity one. No passenger rules were changed.

#### Children

**Practically tested and confirmed.** With stock selection, three initial bicycle orders had one observed adult each. Five site 2 candidate reads involved a Fiat profile. No shared ride was established. In a subsequent unrestricted order from 38 to 25, the bicycle owner was aboard and a linked 13-year-old with education 0.248 was absent. The owner confirmed a staffed school next to parking.

**Further investigation required.** An unaccompanied trip does not identify its purpose or prove a capacity rejection. Compare a parent on a Fiat with one on a bicycle. Check simultaneous occupancy, then the actual activity of both citizens at a staffed leisure facility. Repeat separately for school and kindergarten. A shared parking destination or a later education increase alone is insufficient. Leave child transport optional and use the same bicycle for all households.

#### Return to reserved parking

**Practically tested and confirmed.** In an initial experiment the filter started after a long outbound order. One tracked bicycle went from 28 to 33, received an active return order over 1,042.68 m and reappeared at reserved lot 28. A different bicycle received a 1,680.59 m outbound order from 38 to 33. No corresponding remote arrival or return order was captured. The run recorded 39 and 536 verified redirects at sites 1 and 3. It detached normally.

**Further investigation required.** The short control establishes the observation sequence. The first long attempt cannot distinguish timeout, missed observation and other stock behavior. The revised trip experiment waits for a remote current lot before enabling the filter. Measure the reverse road link independently, match the same vehicle and verify travel in the game to rule out a reset.

**Practically tested and confirmed, order only.** In the next session bicycle 6 was observed at lot 33 with reserved lot 38. The reverse route measured 1,680.59 m. The filter activated, left the reserved candidate under stock control at site 3 and observed the matching return order with the owner aboard. The session recorded 19 verified redirects at site 3. Observation ended before arrival. Labels cannot be matched across sessions.

#### School and Ferris wheel follow-up

**Practically tested and confirmed.** The Inkershta Ferris wheel was operating with eight workers and four visitors on 1 July 1980. A 38-year-old owner matching the observed education level and linked 13-year-old profile drove alone to the adjacent parking lot. The vehicle panel showed one worker, zero students and capacity one. The citizen panel identified the wooden school as the work destination. Another rider at the same lot was shopping. Neither observation establishes a family outing. No shared ride to the wheel was verified.

**Documented, but not tested as a general rule.** The [official citizen guide](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Units) describes children staying home after basic schooling, with university possible for teenagers. The [community personal car guide](https://steamcommunity.com/sharedfiles/filedetails/?id=2840936507) reports occasional school lifts by car. This is secondary evidence and does not establish support on this build or on a one-seat vehicle.

**Further investigation required.** No controlled paired visit by a parent and child to the wheel was identified. Independent child leisure trips appear unlikely. The observations cannot isolate a seat limit or rule out school lifts. Keep both outside the required feature set. No model swap or passenger override is planned.

The same community guide distinguishes scheduled line service from privately owned trips. It reports school lifts as an exception when a parent's shift coincides with the child's school period and suitable parking is available. It describes no shared leisure trips. In the final live trip session, all 158 Fiat orders and 11 bicycle orders sampled exactly one readable rider, the owner aboard. These are repeated order snapshots, not unique trips or a continuous boarding census. The final building-marker extension was smoke-tested while paused. No positive wheel marker was validated in live play.

#### Confirmed long return

**Practically tested and confirmed.** In the repeat session on build 26953348, bicycle 1 received an unrestricted outbound order from reserved lot 38 to lot 33. The test activated the 1,200 m rule at 33. The game panel showed the owner shopping and the bicycle stationary at roughly 10.0 km. The same label received a return order to 38 with enforcement active. The stored reverse connection measured 1,680.59 m.

The vehicle and owner panels showed a homebound journey at 22 km/h and later 10 km/h, with the odometer passing 11.2 km. The displayed total travel timer reached 7 h 44 min against 5 h while movement continued. The probe then recorded lot 38 with both reservation match and enforcement active. On 30 July 1980 the vehicle was stationary and empty at roughly 11.6 km and the owner was home. Stored route length and odometer change are different measurements. This confirms movement and return in this case. It does not establish a general timeout exemption or permission for new long outbound trips.

Sites 1, 2 and 3 recorded 575, 5 and 9,270 inspections, zero unresolved contexts and 11, 0 and 106 verified redirects respectively. The probe detached cleanly. The final MSVC x64 build passed the standalone range assertions including both directions of this connection. Both diagnostic modes attached and detached in paused smoke tests. The game remained responsive.

## Bicycle-only parking

Game 1.2.0.9, Steam build 26953348, disposable comparison republic, 10 December 2026. A new small stock lot beside the Přemo dealer was the only new parking ID, 42. The dealer was 31. These numbers must be rediscovered on other maps. Range enforcement was disabled throughout. See [reproduction steps](../README.md#bicycle-only-parking-experiment).

**Practically tested and confirmed.** An initial observation run saw both models consider 42. One registered bicycle was supplied to the dealer. Seven dealer candidate reads resolved, including 42. No redirects occurred. Two further registered bicycles and a Fiat were supplied during the first active run. Both new bicycles received reservation 42 and subsequently matched it as their current lot. The panel showed three bicycle home reservations. The older 18 km/h control was excluded by the exact model rule.

**Failed first design.** Filtering the three early searches and dealer selection produced 43, 1, 840 and 121 verified redirects respectively. Despite these, a later Fiat appeared as incoming and parked at 42 with its home elsewhere. The early searches alone cannot enforce visitor access. Inspection identified a separate final ranking of lots within walking distance of the selected building.

**Transition caveat.** Five educated immigrants were invited to the nearby block because its ten working-age residents already owned vehicles. The simulation continued briefly between probe versions. The last sample before detach had no Fiat home reservation at 42. The first sampled state after reattachment included one. The exact allocation was unobserved. That reservation was intentionally preserved. Pause during future swaps.

**Revised design.** The final ranking replaces the early education breakpoint. A second Fiat was purchased through the same dealer. The probe skipped 42 during home selection. At the original occupancy threshold below 75 percent, the dealer reported no eligible buyer. Temporarily allowing any occupancy led to a sale with reservation 28. The threshold was immediately restored. At final visitor ranking the probe also redirected a nonresident Fiat away from 42 before scoring, through the caller returning to 0x86F116. This confirms rejection of that candidate. It does not identify which alternative the visitor ultimately used.

**Practically tested and confirmed.** The second Fiat subsequently reached ordinary lot 28. At pause on 27 August 1980 the revised run had the following counters. They include repeated searches. No context failures were reported at these checks.

| Check | Inspections | Verified redirects |
| --- | ---: | ---: |
| Dealer home selection | 215 | 30 |
| Early site 1 | 228 | 27 |
| Final ranking | 57 | 3 |
| Early site 3 | 3,828 | 544 |

All three final skips involved the Fiat without a reservation at 42. The sampled lists showed no additional visiting Fiat after the revision. The previously reserved Fiat remained eligible. The probe detached normally. Standalone MSVC x64 assertions for parking and range passed. The rebuilt audit, active parking and original limit modes each attached and detached on the paused game.

**Further investigation required.** Demonstrate a visiting bicycle arriving at a rack away from home, exercise the second final caller, and repeat on an empty rack with enforcement active before resuming. Test direct purchases and transfers separately. The experiment demonstrates selective access on observed automatic paths. It does not establish universal exclusion, persistent rack identity or combined distance enforcement.

## Combined parking and range

**Practically tested and confirmed, 2026-12-10.** Game 1.2.0.9, Steam build 26953348. MSVC x64 compiled the probe and policy assertions with /W4. Assertions passed, including exact identity, near matches, the inclusive boundary, the next larger float and protected returns.

Saved a separate baseline before construction. Built the local six-space Test Bicycle Rack near housing in Premo. Ran --combined without a lot argument. Only lot 43 matched. The visually identical stock lots 25, 33 and 42 stayed mixed. Stock means the candidate remained available to the game's own checks.

| Observation | Result |
| --- | --- |
| Bicycle to rack 43 | Eligible from 42 at 219.64 m. Skipped from 33 at 1,387.80 m. The reverse leg from 43 to 33 was also skipped for a bicycle based at 43. |
| Ordinary lots | Bicycle eligible at 1,194.97 m including final ranking, skipped at 1,821.21 m. Fiat remained eligible at 1,821.21 m. |
| Fiat to rack | Skipped even at 89.24 m. Final ranking caller 0x86F116 also skipped the rack. |
| Dealer 31 | Skipped rack for Fiat. A Fiat reached ordinary lot 42. Two registered bicycles reserved 43. One reached it before saving. |
| Reload | Detached, saved separately, loaded again in the same game process and restarted the helper. Definition matched again. Both reservations survived. Both bicycles subsequently matched current and reserved lot 43 and appeared in the parking panel. Dealer skipped 43 for Fiat again. |

Verified redirects divided by hits are repeated candidate events. Neither run reported unresolved contexts at the four sites. Both detached normally.

| Stage | Before save | After reload |
| --- | ---: | ---: |
| Early 1 | 37/231 | 7/49 |
| Final ranking | 1/35 | 1/10 |
| Early 3 | 574/3716 | 133/840 |
| Dealer | 1/39 | 11/88 |

**Further investigation required.** A near final bicycle candidate was observed. An over-limit rejection specifically at final ranking remains unconfirmed. The earlier long return used range-only mode. Repeat it with combined mode. Place another rack near shopping, leave a mixed lot nearby and track a visiting bicycle through arrival. Repeat with no eligible alternative and inspect retries. Check manual purchases and transfers separately. No global exclusion or permanent enforcement is established.

## Bicycle dealer

**Practically tested and confirmed, 2026-12-10.** Steam build 26953348, game 1.2.0.9. Built the local dealer beside the rack on a separate copy. Invited two groups of ten residents to provide workers and buyers. Used university preference and the 75% parking threshold. MSVC x64 /W4 builds and standalone assertions passed. Regenerated both fixtures separately and compared local output, with only line ending differences in dealer render configuration.

| Check | Observation |
| --- | --- |
| Purchase catalog | Both a Fiat and bicycles could be bought for the test dealer. No import exclusion. |
| Mixed stock | Dealer 44 was recognized by definition. Started with bicycle, Fiat, bicycle. After the first allocation the helper skipped Fiat at index 0 and accepted bicycle at index 1. Both bicycles reserved and reached ordinary lot 38. |
| Fiat alone | The panel still counted one available Fiat, showed 100% progress and waiting buyers. No Fiat handover was observed there while attached. |
| Ordinary dealer | Dealer 31 offered a Fiat normally, skipped rack 43 and assigned ordinary lot 38. Arrival was not confirmed in this run. |
| Reload and reattach | Fresh stock again produced a Fiat skip followed by bicycle allocation to 38. |

The mixed run recorded 1,036 offer checks, 1,023 verified skips and 13 common exits. The repeat recorded 74 checks, 73 skips and one exit. Neither reported unresolved offers. These counts include repeated checks of the same stock. Range and parking redirects continued. Both sessions detached normally.

**Further investigation required.** The previously listed Fiat was absent after detached save/load. The repeat also showed an empty sales list after stopping the helper. No trace covers those transitions. Do not infer sale, deletion or persistence from the panel alone. Pausing alone is insufficient evidence of protection. Avoid incompatible inventory. Test catalog filtering before payment, freight delivery, loading with protected stock and larger populations before release.

## Dealer purchase catalog

**Practically tested and confirmed, 2026-12-10.** Paused on 15 September 1980 in the disposable republic, Steam build 26953348, game 1.2.0.9. MSVC x64 /W4 build and standalone policy assertions passed.

| Check | Observation |
| --- | --- |
| Baseline at bicycle dealer 44 | Five ruble pages of original vehicles, six with Workshop enabled. |
| Attach with existing list | Sorting by name still showed cars. Close and reopen before buying. |
| Fresh ruble list | Empty with original objects alone. With both sources enabled the sole entry was Test Bicycle 0 kW 22 km/h. |
| Buy once | Balance fell from 9,224,494 to 9,224,482 rubles. Dealer stock rose from zero to one Test Bicycle. No save was overwritten. |
| Dollar list | Empty both before and after enabling Workshop. |
| Ordinary dealer 31 | Five original ruble pages including F 126p on page one. No control purchase. |

The helper detached normally after 2,080 candidate checks, zero unresolved contexts counted and 1,183 verified skips. Counts include repeated and intermediate candidates. No simulation trips ran in this test.

**Further investigation required.** Concurrent coverage, cached purchase commands, freight, reload, other currencies with eligible models and other builds remain unverified. The earlier mixed-stock results describe the default simulation mode.

## Unified session

**Practically tested and confirmed on 2026-12-15.** The installed executable matched the pinned 1.2.0.9 hash (Steam build 26953348). MSVC x64 /W4 compilation and policy assertions passed. The owner reopened stopsave. Tests ran at normal speed from 15 to 18 September 1980. No manual save was made.

- Both early searches, final ranking, dealer selection, home assignment and dealer exit ran on the window thread. Catalog candidates ran on a different thread. No pause or mode switch was needed between shopping and simulation.
- With Workshop enabled, dealer 44 listed only the 22 km/h bicycle at 12 rubles. Bought one additional bicycle. Two bicycle handovers reserved lots 43 and 39. Arrival at rack 43 was confirmed. Arrival at 39 was not verified.
- Ordinary dealer 31 showed five original pages. Bought an F 126p there. Its allocation skipped rack 43 and reserved ordinary lot 39. Final visitor ranking also skipped a Fiat at 43. The first rack sample already showed two Fiat reservations. One later appeared current there. The rule protects existing home returns.
- Both early searches retained a 512.43 m bicycle candidate and rejected 1,680.59 m. The 1,387.80 m link from 43 to 33 was also rejected.

| First run | Checks | Verified skips |
| --- | ---: | ---: |
| Catalog across both dealers | 1792 | 895 |
| Dealer offers | 3 | 0 |
| Home selection | 29 | 2 |
| Early search 1 | 104 | 19 |
| Final ranking | 16 | 1 |
| Early search 3 | 1136 | 192 |

All three retained offers reached the common exit. No unresolved contexts were counted. These are candidate checks, not unique trips. Mixed stock rejection was tested separately in the earlier dealer experiment.

After rebuilding, the untimed default launcher repeated the bicycle-only list (896 checks, 895 skips), both early searches and final ranking. Both sessions detached normally via the stop marker. **Further investigation required** for extended runtime, repeated game restarts, load transitions and different thread scheduling.

## Matched depot speed test

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348, 2026-12-15. The isolated speedbase checkpoint precedes the purchase of five 30 km/h bicycles at the normal Přemo dealer. The mixed private fleet is saved in speedmix. The speedfleet checkpoint contains both transfer groups. No native filter ran during timing. The 30 km/h draft retained 0 kW and 0.02 t. The stock two-horse passenger carriage was available in this save despite its historical dates. Its purchase panel displayed 19 km/h, 4 kW and 20 passengers.

One pass per vehicle per setting, same direction on the same straight after the Inkershta depot exit. Times are interpolated between script samples about 0.51 s apart. Hundredths identify the calculation, not measurement accuracy. The ratio uses unscaled script seconds. Script game time advanced at 1x and 2x respectively.

| Vehicle | Normal seconds | Fast seconds | Fast game seconds | Speed ratio |
|---|---:|---:|---:|---:|
| Test Bicycle 22 | 21.15 | 7.25 | 14.51 | 2.92 |
| Test Bicycle 30 | 21.03 | 7.23 | 14.45 | 2.91 |
| Horse carriage | 11.99 | 4.11 | 8.22 | 2.92 |
| F 126p | 6.83 | 2.28 | 4.55 | 3.00 |

The section spans about 68 map metres. At normal speed the bicycles averaged about 3.2 m/s each. Their early intervals were near 2.5 m/s and their late intervals near 4 m/s. The Fiat slowed behind traffic. These are empty transfers in traffic, not top speeds or full citizen journeys. Different vehicles were used for the second batch. The difference between bicycles is smaller than one sampling interval. No meaningful advantage was established here.

**Technically suspected.** Acceleration after leaving the depot dominates this section. Isolate that effect next by comparing the existing 1 kW control and the 0 kW model at the same cap, with single departures and a longer straight. The fuel-consuming control is for diagnosis only.

**Further investigation required.** Person samples at both settings produced no reliable continuous walking track. Many positions were outside the town, stationary or shared. The last capture lacked an end marker. Do not infer a pedestrian speed or relative scaling from vehicle data. For an independent check, use a straight gravel path beside two surveyed landmarks, keep the camera fixed, follow one visibly walking adult between both marks and time at least three uninterrupted crossings per setting. Record path length, direction and elapsed real seconds. Exclude queueing, parking and boarding. Compare distance divided by elapsed time on the same surface. [Footpath surface differences](https://wiki.hoodedhorse.com/Workers_Resources_Soviet_Republic/Footpaths).

The initial experimental script used an array for log output and a critical section. Its log contained repeated single characters and the game exited. Cause unresolved. After restarting from speedbase, scalar logging without a critical section completed both transfer batches. No repeated game exit was observed. Use disposable saves. The rebuilt optional dealer/range/parking helper passed local policy assertions for both variants. Live enforcement for the 30 km/h variant remains untested.

## 5 kW private vehicle drive comparison

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348. After a delayed initial load and restart, speedfleet loaded with both variants enabled. No causal link to the earlier delay was established. With stock routing, the Inkershta road depot showed only Control in the Bike5 search. The normal Přemo dealer offered both. Two Wire vehicles and one Control were purchased there. The separate drivewire save preserves the result on 6 October 1980. The depot Control remained parked and is excluded from the road comparison.

| Model | Script power | Electric flag | Observed result |
|---|---:|---:|---|
| Original 22 | 0 kW | 0 | Zero reported capacity, moved between snapshots despite the previously observed 500 V display |
| Bike5 Wire (two units) | 5 kW | 1 | Zero reported capacity, 500 V, both assigned to different residents, one passenger and a parking reservation each, route warning, 0.00 km |
| Bike5 Control | 5 kW | 0 | Assigned and moving at 22 km/h, fuel gauge dropped from 20% to 15% |

The two Wire positions were unchanged from purchase. The dealer Control moved approximately 225 m in a straight line between snapshots. Use the vehicle panel for fuel percentages because script logging rounds the small raw values to two decimals. The station target field stayed at -1 even for the moving private Control. Use the displayed parking reservation for private trips.

**Not supported in this setup.** Adding the two stock trolleybus emitters does not provide usable private travel on this ordinary road network. The original 0 kW model has a different electric flag. A voltage dial alone cannot establish propulsion type.

**Further investigation required.** A requirement for trolley infrastructure is consistent with the depot exclusion and route warnings. No electrified comparison route was built. The precise failing route check remains unknown. Keep Wire experimental and use speedfleet for further work. The temporary measurement script was restored.

## Bike5 fuel overrides

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348. Starting from speedfleet, five new personal road vehicles completed both Inkershta depot transfers at fast game speed. All used 5 kW and a 22 km/h cap. Installed definitions differed only by name and the two directives below. The local fueltest checkpoint contains all five back at the original depot. Three complete F5 captures were recorded after correcting an integer sleep argument. The regular measurement script was restored.

| Model | $FUEL_CAPACITY | $FUEL_CONSUMPTION_PER_SECOND | Reported tank (L equivalent) | Outbound moving window (L used) | Return start → end (L) | Return use (L) |
|---|---:|---:|---:|---:|---:|---:|
| Control | absent | absent | 26 | 0.70 | 24.53 → 23.04 | 1.49 |
| Tank | 0.1 | absent | 26 | 0.70 | 24.50 → 23.01 | 1.49 |
| Zero | absent | 0 | 26 | 0.70 | 24.48 → 22.95 | 1.53 |
| Both | 0.1 | 0 | 26 | 0.70 | 24.43 → 23.05 | 1.38 |
| Low | 0.1 | 0.00001 | 100 | 0.30 | 99.36 → 98.73 | 0.63 |

The first capture started after dispatch. The shared interval from F5_T 11.53 to 32.63 precedes refuelling. All five positions changed. The second capture shows all five refilling, including Low from 18.58 to 99.98 between 4.26 and 6.33. No exact search threshold was measured. The third capture covers the complete return from 0.00 to 91.30 without refill. Departures and parking slots varied. Low used about 58% less fuel than Control on this return and lost 0.63% of capacity versus 5.73%.

**Not supported by these settings.** Zero did not eliminate consumption. Low still refuelled and took a much larger initial fill. A larger tank alone did not change the reported capacity.

**Further investigation required.** Test smaller positive rates at fixed capacity and then reduce capacity to limit initial fuel cost. Check a dealer assignment and subsequent private trips. This single depot round trip cannot establish annual refill frequency, the minimum accepted rate or whether a positive rate alone suffices.

## Minimum fuel comparison on 5 kW bicycles

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348. From speedfleet, one vehicle per variant plus Low completed both Inkershta transfers at fast speed. All started at 20% capacity. The installed files matched Control apart from names and fuel directives. The [measurement procedure](technical_analysis.md#minimum-fuel-comparison) uses a read-only game script. The separate minfuel save contains all five back at the original depot. The speed script was restored and its hash verified.

| Model | $FUEL_CAPACITY | $FUEL_CONSUMPTION_PER_SECOND | Outbound refill | Return start → end (mL equivalent) | Return use (mL) |
|---|---:|---:|---|---:|---:|
| A | 0.1 | 0.000001 | Yes | 99938.92 → 99877.84 | 61.08 |
| B | 0.1 | 0.0000001 | Yes | 99990.02 → 99980.20 | 9.82 |
| C | 0.1 | 0.00000001 | No | 20000.00 → 20000.00 | 0.00 measured |
| D | 0.001 | 0.00000001 | Yes | 999.34 → 998.76 | 0.58 |
| Low reference | 0.1 | 0.00001 | Yes | 99350 → 98690 | ~660 |

Three completed F5 blocks contained 45 time markers each. C held 20000.00 mL in all 130 complete C rows (44, 44 and 42). Its sampled x/z path covered approximately 372 map metres outbound and 358 back. C was already parked at depot 4 while the other four refilled. During the shared moving window from 28.35 to 41.26 in block one, A, B, C and D lost 18.55, 2.03, 0.00 and 0.18 mL respectively. Return totals include different bay positions and dispatch times. No return refill was observed.

**Technically suspected.** Small per-step deductions may round away at C's larger absolute fuel amount. D consumed fuel with the same configured rate. No rounding mechanism or universal threshold has been established.

**Further investigation required.** Retest C at normal speed and after reloading. Check dealer delivery and recurring citizen trips before relying on this result. The vehicle still has a 100 L equivalent tank. No fuel logic was disabled and the depot test cannot guarantee long-term independence from stations.

## MinC in private service and on foot

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348. [Method](technical_analysis.md#minc-private-ownership-and-persistence). The stock dealer in Přemo received four 5 kW, 22 km/h MinC vehicles. When buyers were scarce, the dealer's parking criterion was relaxed from <75 to Any in the test save on 14 October 1980. All four eventually acquired an owner and moved with an occupant. The vehicle panel showed one passenger and a parking reservation. No native range or parking filter was part of this test.

The first two runs contained 59 and 60 readable rows per vehicle respectively out of 60 scheduled frames each. Slot 69 moved to building 39 and slot 70 was still travelling when recording ended. Their occupied movement spanned approximately 328 and 1325 map metres respectively. Every reading was 20000.00 mL equivalent, including normal and fast travel.

Saved mincstart on 21 October 1980 and reloaded through the game menu. Both assigned owner IDs matched across the recording gap. Slot 69 remained parked, slot 70 was further along with one occupant and reached building 25. Some simulation time elapsed between recording and saving. Slots 71 and 72 were still at the dealer on reload and left later. Slot 66 remained the parked depot reference. All five fuel readings matched before and after reload.

### Relative movement in Přemo

**Practically observed, approximate.** Distances below are map metres per real second. The vehicle values use six successive cruising intervals per setting, excluding speed changes. Normal run 1, slot 69 covered 74.83 m from game time 79.96 to 92.14. Fast run 2, slot 70 covered 213.26 m from 93.52 to 117.89. The game clock advances about twice as fast at fast speed. Thus 8.75 m per fast game second corresponds to about 17.5 m per real second.

| Setting | MinC cruising | Pedestrian on level path | Cross-check |
|---|---:|---:|---|
| Normal | 6.1 | 35.19 m / 3.877 s ≈ 9.1 | Roadside 35.94 m / 4.158 s ≈ 8.6 |
| Fast | 17.5 | 31.97 m / 1.305 s ≈ 24.5 | Same path, about 33 m / 1.260 s ≈ 26 |

The camera stayed fixed for each pair of frames. We visually followed rightward walkers near the dealer, measured ground distances with the in-game survey tool and timed capture requests. The second fast estimate uses displacement of about 450 pixels against 439 pixels for 31.97 m on the same path. Capture latency, foot position, perspective and individual speed limit precision. These are separate short observations on different routes. The observed pedestrians outpaced MinC at both settings. The sample is too small to establish an exact scaling law or compare complete door-to-door journeys.

**Technically suspected.** If cruising speed scales linearly with the cap, matching the observed dedicated path requires roughly 31–33 km/h. A separate 35 km/h trial would test for a small advantage. Acceleration, junctions and walking to parking may still dominate short trips. The cap remains 22 km/h.

### Extended private run

**Practically tested and confirmed.** Run 3 recorded all 180 samples per vehicle over 84 elapsed days from 21 October 1980 to 13 January 1981, mostly at fast speed. The script ended normally. Saved mincend on 14 January and verified restoration of BicycleSpeed.txt by hash. No negative fuel change was measured across the three runs. Two increases occurred.

| Slot | Occupied movement after reload (km) | Fuel (L equivalent) | Observations |
|---|---:|---|---|
| 66 | 0 | 20 | Depot reference |
| 69 | 0 | 20 | Stayed at parking 39 |
| 70 | 3.25 | 20 | Parking 25, 33 and 42 |
| 71 | 14.54 | 20 → 100 | Frames 61–62, then 9.17 km at 100 |
| 72 | 10.43 | 20 → 100 | Frames 54–55, then 6.13 km at 100 |

Distances are sums of sampled horizontal segments, excluding gaps, changes of owner ID and intervals with either endpoint unoccupied. Post-fill sums require both endpoints at 100 L. Parking types were verified with the station snapshot. Owner ID changes while parked prevent inferring a count of individual users.

**Strongly supported inference.** Both increases followed approaches to gas station 19 at (−3747.77, 2706.14). The last 20 L readings were about 17 and 36 m from its centre respectively. Both vehicles reversed course, reached 100 L between samples and subsequently parked. The snapshot also identified station 21 near the earlier depot refills. The precise pump interaction and station inventory were not sampled. Budget for a possible initial 80 L refill per vehicle even with negligible running consumption.

**Further investigation required.** MinC retained its fuel system. This test cannot establish indefinite independence from refuelling or behaviour without a reachable station. A smaller tank paired with a proportionally smaller positive consumption rate could reduce the initial refill expense. Check parsing, starting level and measurable draw before adopting it. The previous MinD result rules out shrinking capacity alone at the tested rate.

## Pace, traffic and proportional fuel scaling

**Practically tested and confirmed** on 1.2.0.9, Steam build 26953348, 2026-12-15. [Procedure and model codes](technical_analysis.md#pace-and-small-tank-experiments). All eleven new workshop vehicles were purchased and driven. Definitions matched MinC except for names, speed and fuel settings. All use 5 kW. The first fleet is saved in scaletest. During an attempted restart of the reader a quick save accidentally replaced the disposable speedfleet checkpoint with the second group. The original 3 October copy was not found. Use speedmix as the earlier fallback. The game was left paused and the original measurement draft restored by hash.

### Speed and passing

Map metres per real second on the same roughly 102 m road section. Normal means outbound, fast means return. Columns show the first and second fleets. These are mixed traffic measurements, not isolated maximum speeds.

| Model | Normal 1 | Fast 1 | Normal 2 | Fast 2 |
|---|---:|---:|---:|---:|
| MinC 22 | 6.11 | 17.47 | — | — |
| Pace35 | 9.73 | 17.47 | 9.76 | 17.46 |
| Pace40 | 6.61 | 21.55 | 7.17 | 31.08 |
| Pace45 | 12.24 | 34.38 | — | — |
| For T | — | — | 13.68 | 21.93 |

The best short normal-speed windows for 35, 40 and 45 reached 9.86, 11.21 and 12.61 respectively. Traffic matters. During run 4 from 68.22 to 74.11 seconds Pace35 followed Micro9 at an almost constant 7.7 m separation. Pace40 passed the carriage near 60.7 seconds. In run 3 For T moved from behind Micro9 at 31.21 seconds to nearly alongside at 32.84 seconds (3.25 m lateral x difference), then ahead by 35.51 seconds. A slower vehicle can hold up followers and passing is possible. No network-wide jam rate was measured.

The carriage crossed the normal-speed section across two log blocks. Within block 4 it covered about 62.4 m over 11.89 real seconds (5.25 m/s). Its return included about 95 m in 6.4 seconds (about 15 m/s) before the feed reading went negative. The final parked reading was −36308 ppm. Do not extrapolate further carriage endurance from this run. The earlier walking observations (8.6–9.1 normal and 24.5–26 fast) were on a different surface. Walkers outpaced the measured carriage. The early For T was faster than walking on the normal-speed straight. The 45 installed DLC3 definitions with SKILL_PERSONAL and MOVEMENT_SPEED span 50–140 km/h. The tested dlc3/vehicles/personal_for_t lists 1908–1927, 15 kW and 50 km/h. Only this early car was timed here.

### Tank results

| Group | $FUEL_CAPACITY | $FUEL_CONSUMPTION_PER_SECOND | Observed final fill |
|---|---|---|---|
| MinC and Pace35/40/45 | 0.1 | 1e-8 | All 100% in fleet 1 |
| Tank3, Tank4 | 1e-3, 1e-4 | 1e-10, 1e-11 | Both 20% |
| Tank5, Tank6 | 1e-5, 1e-6 | 1e-12, 1e-13 | Both 100% |
| Micro6 through Micro9 | 1e-6 through 1e-9 | 1e-15 through 1e-18 | All 20% |

Powers of ten above abbreviate full decimal strings in the installed files. The reader confirmed capacities down to 0.001 mL and 20% starting fill. All Micro variants returned to depot 14 with 200000 ppm in every available sample, including the final paused snapshot. Pace35 reached 100% and Pace40 remained at 20% in fleet 2. In fleet 1 decreases of only 0.08–0.11 ppm preceded fills. Tank6 took about 895 sampled metres on return versus 339 for Tank3. Even a very small refill can carry a large detour. The measured changes are near floating-point precision. The cause of the decreases and exact station trigger remain unproven.

Four ended blocks contained 169, 170, 170 and 170 readable time markers. Occasional rows were missing. The first return recording included the end of outbound travel for two vehicles. Block 4 switched to fast after the carriage arrived. The fifth block was a two-frame paused check after return. No claim of continuous observation across gaps.

**Further investigation required.** Micro9 is the smallest working combination tested, not a parser limit. The API exposes tank capacity but does not confirm the stored rate. Test Micro6 first in private ownership across reload and long journeys. A repeatable 1 mL setup would already make an 80% refill less than one mL. Keep the 22 km/h baseline for a range-first trial. Consider 35 km/h if trip completion or queuing warrants it.

## PathTest in Přemo, 1.2.0.9, Steam build 26953348

**Practically tested and confirmed.** The isolated road served a ten-place depot and a staffed dealer. The walking overlay traced the footpath to the main network and reported 338 m to a residential building. The dealer reported no reachable parking. A second ten-place depot and a bicycle test dealer were on the main network.

* All eight PathTest entries could be purchased at the main depot. The 30-frame script run read both skills in the specified order for PA, AP, PF, FP, PC and CP. See the PathTest table in technical_analysis.md.
* The group transfer reported the first stop unreachable for P. A separate PA order returned the same error. All eight stayed at the source depot during sampling. The A control also showed a route warning.
* With Workshop entries enabled and the same PathTest search, both dealers offered only P. The connected dealer sold one P. At sample 24 it had an owner and one occupant. Its position changed through sample 29 with the same owner.
* The local follow-up save is pathdone. Keep WIP 1900120129 installed for that save. The diagnostic draft was restored after the run.

**Unsupported in this workflow.** None of the six combinations preserved normal dealer procurement. Keep the personal-only baseline.

**Further investigation required.** No owned hybrid was available to test a private footpath trip. A depot order does not test emergency dispatch. Whether access depends on the active assignment or a separate routing rule is unknown.

## Fire engine access in Přemo (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** Save firebase preserved the original road layout. Save firepath preserved the rebuilt layout before either new dispatch. Both footpath targets appeared in the station survey. The station listed 25 buildings including both houses and the new electrical substation. The separate depot and dealer across the pedestrian link were absent. This list alone does not establish a route.

The same Skd 706 RTHP (slot 81, station 49) responded to three confirmed simulated fires. Each target had three positive bFireEnabled samples. The vehicle reached each building and returned to station 49. The station target field stayed at -1 throughout. The current building field and coordinate tracks established arrival and return.

| Destination | Final access | Time from common road point to arrival | Approx. sampled round trip |
|---|---|---:|---:|
| Brick house 51 before rebuild | Road | 5.9 s | 386 m |
| Same brick house 51 after rebuild | Footpath | 13.0 s | 448 m |
| Electrical substation 52 | Footpath | 10.8 s | 384 m |

The outbound tracks crossed Z=3760 at X near -4371.58. Linearly interpolate the first crossing between adjacent samples, then subtract that timestamp from the first current-building match using Script_GetGameTime. All approaches used normal speed. The road control later switched to fast. Distances sum consecutive X/Z displacements from first observation through station return, including building entry shifts. Substation sample 9 was missing before the crossing. These are individual runs with different bends and lengths, so the times cannot isolate a speed penalty.

The engine visibly left the road and used different branches to reach the two buildings. The return tracks followed those branches back to the main road. The substation reported no power before dispatch. Earlier requests at the separate country house did not produce a verified fire or departure, even though it appeared in the coverage list. Exclude these from routing conclusions.

**Further investigation required.** These trips show final access and return. They do not establish preference when both modes are available, a maximum path length, through travel between two road networks, construction vehicle behaviour or access by privately owned bicycles. Keep emergency skills out of the dealer baseline.

### Isolated road with a pedestrian link (same build)

**Practically tested and confirmed.** In fireisle, Přemo brick house 4 (53) had a road entrance on the isolated depot network. The only inter-network link was a pedestrian path. Station 49 listed 25 buildings, including brick house 51 and substation 52. It omitted house 53, depot 47 and dealer 48.

The vacant house had a confirmed simulated fire. All 108 readable observations showed an active fire, two or three station workers and truck 81 stationary at station 49. The game clock advanced from 1.23 to 25.21 seconds during sampling, then repeated the paused time. Manual dispatch highlighted the house in red with “Keine Straßenverbindung mit dem Bauamt.” This wording appeared in the fire station tool. It does not establish how construction vehicles route.

**Interpretation.** The pedestrian link did not allow fire dispatch onto a second road network in this layout. A successful final footpath approach does not establish a general shortcut permission.

### Direct footpath to the same house (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** With the same fire still active, the owner added a direct footpath from the main road loop to house 53 and retained its isolated road entrance. Station 49 now listed 26 buildings including 53. Depot 47 and dealer 48 remained absent. No second fire or new manual dispatch was requested.

Truck 81 left automatically on resuming play. Its first observations away from station 49, at house 53, leaving 53 and back at 49 were at 3.69, 47.81, 66.07 and 98.69 seconds on the script clock. The game reported “Feuer gelöscht!” and the truck was visible returning along the new path. The outbound approach ran at normal speed. Fast mode was enabled partway through the return.

**Estimate.** Outbound samples 76–87 on the straight approach span about 57 m in X/Z before the building entry shift. This is a partial segment, not a measured length limit. The complete sampled round trip was about 939 m including entry shifts.

**Further investigation required.** In this layout a direct pedestrian entrance enabled service despite the isolated road entrance. The two road networks remained separate for dispatch purposes. Private bicycle access and route preference with two reachable approaches remain untested. Local save fireisle preserves the pre-fire layout and firelink preserves the result.

### Direct pedestrian entrance to parking (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** In firelink, isolated dealer 48 had zero parking entries and four walking destinations of type 38, the nearest at 206.92 m. The owner added lot 54 on the main road network and pedestrian links including direct access from the isolated road. The post-build layout is saved locally as parklink.

| Query for lot 54 | Isolated dealer 48 | Main network dealer 44 |
|---|---:|---:|
| Walking distance | 56.71 m | 57.72 m |
| Parking list distance | Absent | 57.72 m |

Both post-build surveys agreed before and after advancing the simulation. Dealer 48 had six walkable lots and zero parking entries. Its staffed panel showed “Keine erreichbaren Parkplätze” with no stock. Lot 54 listed eight lots and two dealers, excluding 48. Its finished road and pedestrian entrance fragments measured 20.54 m and 20.37 m respectively. The pedestrian entrance fragment at house 53 measured 77.93 m. This refines the earlier partial track estimate without establishing a maximum.

**Scope.** The new lot and paths were added together. The near-equal dealer distances provide a control for proximity. The missing connection is observable before vehicle selection. No vehicle sale or owner trip was attempted in this comparison.

### Paired lots across a pedestrian link (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** Starting from parklink, the owner added lot 55 on the isolated road beside dealer 48. The post-build layout is saved locally as parkpair. Two completed ParkingAccess surveys, separated by normal simulation time, agreed in both directions.

| Pair | WALK each way | PARK each way |
|---|---:|---:|
| Main lot 54 and isolated lot 55 | 80.37 m | Absent |
| Isolated dealer 48 and lot 55 | 65.95 m | 65.95 m |
| Isolated dealer 48 and main lot 54 | 56.71 m | Absent |

Lot 54 retained ten PARK entries. Lot 55 listed only dealer 48, and dealer 48 listed only lot 55. The dealer's parking warning disappeared. The panel still reported no stock and no eligible buyers under the current settings.

**Scope.** The missing cross-network connection also affects lot-to-lot candidate lists. The personal vehicle filter has no candidate to admit for that pair. No sale, private trip or emergency skill change was attempted. This comparison does not establish how a vehicle would move if a route were supplied separately.

### Road construction and traffic controls (1.2.0.9, Steam build 26953348)

**Practically checked in the UI.** In paused parkpair the road toolbar exposed asphalt construction, one-way designation and waypoint placement. Traffic simulation initially showed Simple. Temporarily selected Complex, reopened the road toolbar, restored Simple and verified it in game settings. No road or sign was placed and no new save was written manually.

**Further investigation required.** The toolbar check did not establish the full sign catalogue or available weight increments. No custom road, lane or vehicle restriction was installed. No bicycle versus Fiat route test was performed. See the bicycle roads analysis for the proposed comparison.

### Vehicle-specific route comparison on parkpair (1.2.0.9, Steam build 26953348)

**Practically tested in game.** The read-only road survey logged all 380 fragments in the paused test layout. The original diagnostic script was restored and hash checked. No in-game road was marked or restricted.

**Confirmed offline only.** Excluded 23 nonzero nOneWay fragments. Compared one direction for each of 36 connected lot pairs from the parking survey. Eight involved lot 28 with two entrances and were excluded. The other 28 shortest distances matched within 0.01 m at printed precision. Lots 54 and 55 remained disconnected.

For lots 25 and 33 the game list and unrestricted calculation both gave 666.46 m. Marking the 20 m fragment 317 as cycle-only in memory produced the following results in both directions.

| Model | Distance | Outbound start |
|---|---:|---|
| Registered 22 and 30 km/h bicycles | 666.46 m | 318, 317, 307, 304 |
| Fiat 126 and unknown identifier | 786.94 m | 318, 315, 300, 313, 303, 306, 304 |

Restricting fragment 346 between lots 39 and 43 instead left 89.24 m for the registered bicycle and no path for the Fiat in this reduced graph. Synthetic tests passed for a bypass, no bypass, reverse travel, unknown model, ambiguous entrance, malformed index and excluded one-way fragment.

**Untested in game.** No vehicle followed a custom route. No reservation, rerouting, shortcut use or exclusion was verified under live traffic. These figures compare geometric distances only.

### Inkershta branch baseline (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** In parkpair with simple traffic, 180 sampling iterations at fast speed captured five occupied Fiat departures from lot 25 across the diagonal (fragment 307) and then the shared road (304). Slots 11, 22, 41, 13 and 43 each had at least two interior diagonal observations in order. Four approaches from the shared road used the longer branch (315) into 25. Slots 13 and 43 each showed both sequences. Two additional arrivals started within the bypass and were excluded from the complete approach count.

The measurement establishes branch use at lot 25. It does not establish that these were trips to or from lot 33. No registered bicycle crossing with a lot 25 observation was captured. A distance match in the offline graph does not establish the branch selected in each direction. The pre-control copy is routebase.

**Practically tested and confirmed.** After the one-way tool rejected the change as unfinished, a paused status probe in routebase read bFinished=1, bBlueprint=0, bConstructionActive=0, nLevel=1, nSubLevel=0 and nOneWay=0 on the 93.69 m fragment 307. The 20 m connector 317 also reported finished and two-way. The parking list still gave 666.46 m for both 25 to 33 and 33 to 25. The reason for the tool message remains unresolved. This attempt is not a diversion test.

**Practically tested offline.** The road comparison regression suite passed. Replaying the original survey with 25 33 307 instead of 25 33 317 gave the same paths for this pair. Both registered models retained 666.46 m via 307. The Fiat and unknown model used 786.94 m via 315, adding 120.48 m. These are geometric predictions. The observed Fiat approaches already demonstrate why the shortest distance alone is insufficient to identify an actual route.

### Inkershta one-way control (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** The owner successfully marked the same diagonal in routebase. No change of road level was observed. Fragment 307 retained its surveyed endpoints and length and changed from nOneWay=0 to 2. Connector 317 and bypass 315 stayed two-way. While paused, the parking list changed from 666.46 m to 786.93 m for 25 to 33 (+120.47 m). The reverse entry remained 666.46 m.

**Confirmed offline.** Replaying the baseline survey with only the observed direction change on 307 produced 786.94 m outbound for all models. With the additional bicycle-only policy on 307 the two registered bicycles retained 666.46 m inbound and the Fiat took 786.94 m inbound. Regression tests passed including an outbound dead end, reverse access and model restrictions.

**Practically tested and confirmed.** The run ended with 179 parsed time markers out of 180 requested. All five complete occupied Fiat departures from 25 used 315 then 304 (slots 14, 15, 19, 17 and 11). A sixth departure reached 315 before the observation ended. Four complete approaches used 315, as in the baseline. This is a before/after comparison of branch use, not a paired trial with identical destinations. No bicycle was observed crossing with a lot 25 record. The test verifies a stock diversion only. The game was paused and the original diagnostic draft restored.

### No personal cars on the inbound bypass (1.2.0.9, Steam build 26953348)

**Practically tested.** In routebase the owner placed a personal car ban towards lot 25 on the bypass beside the shopping centre. Complex traffic was enabled and the inbound one-way diagonal remained. The previous 56 m edge became 20 m (315) plus 36 m (380), both two-way. The parking list still gave 786.93 m from 25 to 33 and 666.46 m in reverse. The earlier unsigned run used simple traffic, so this is not a single-variable comparison.

All five complete Fiat arrivals in 180 samples used the diagonal. Slots 13 and 15 first approached the signed junction, reversed along the outer road and then took the diagonal. Slots 16, 22 and 14 approached directly. All six complete departures used the bypass in the permitted direction. No registered bicycle was observed at 25. Route caching, bicycle exemption and per-model filtering remain unverified.

### Phase A schedule visibility (1.2.0.9, Steam build 26953348)

**Practically tested.** In the first 110-frame read-only sample in the running routebase copy, occupied vehicles outside buildings reported one schedule entry and nBuilding_StationBuildingTargetID=-1 throughout (583 Fiat, 291 bicycle 22 and 110 bicycle 30 observations, not distinct trips). The next run used Vehicle_Schedule_StationGetBuildingID with index zero when the count was positive. The first run used the same field position for the general target and cannot be analyzed as schedule data.

**Practically tested.** The second run ended with 109 parsed time markers. Eight complete Fiat trips had a stable first schedule entry equal to the observed arrival (28 to 33 twice, 33 to 28, 25 to 46 twice, 25 to 28, 33 to 54 and 33 to 38). A 22 km/h bicycle targeting 25 crossed the diagonal as did Fiats targeting 25. The bicycle was already moving at the start, its owner index changed during sampling and the window ended on the diagonal. No matched complete bicycle and Fiat pair was established. No schedules were changed.

**Further investigation required.** Read a genuine road waypoint from an idle reference vehicle's schedule and check whether it has a usable building ID or only a waypoint flag. A building-only insertion cannot be assumed to reproduce a hub waypoint. Test insertion only in a disposable copy with a confirmed ID and verify preservation of the original destination, ownership, parking and return. A waypoint would steer one trip, not enforce general road exclusion.

### Phase A road waypoint control (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** Saved hubtest separately while paused. The owner's F 126p in depot 18 had one manually assigned road waypoint. Of 12 vehicles with a first stop in the snapshot, only slot 61 returned waypoint flag 1. Vehicle_MovementBuilding_GetID returned -1 and Vehicle_Schedule_StationGetBuildingID left the initialized -99 sentinel unchanged. Both getters agreed on nonnegative IDs for the other 11 entries.

In this disposable session only, with the ownerless Fiat still in the depot, Vehicle_Schedule_AddNewStop(61, 25, 0) produced two entries. The original waypoint stayed first. The second entry was parking lot 25, shown as a 100% unload stop in the UI. After verifying both entries, Vehicle_Schedule_RemoveStop(61, 1) restored a single entry. A fresh read matched the original waypoint flag and both building getter results. No citizen trip was edited, no vehicle was dispatched and the diagnostic draft was restored.

**Further investigation required.** This does not establish that order zero always appends or that a private vehicle can process an intermediate stop without ending its trip. No model-specific diversion was achieved.

### Phase A occupied Fiat control (1.2.0.9, Steam build 26953348)

**Practically tested and confirmed.** In the paused disposable hubtest session, a local one-shot script checked vehicle model, slot, known owner, occupant, outside-building status, one existing destination and a valid second parking building. The occupied personal_f126 in slot 17 had current index 0 and sole target 25. Vehicle_Schedule_AddNewStop with building 33 and order 0 produced [25, 33] with current index 0. After checking both IDs the script removed index 1 in the same paused invocation. The original owner, occupant count, index 0 and sole target 25 were present afterwards. A separate WaypointRead pass confirmed the original schedule. Do not replay slot IDs across loads.

Only after restoration did simulation resume. A bounded 90-frame check observed that Fiat enter 25, clear its stop and depart towards 28. No motion with an extra stop was tested. The car was already near the destination. This tests immediate schedule semantics, not an earlier route search or internal reservation state. The original diagnostic WIP was restored.

**Further investigation required.** An unmodified 22 km/h bicycle targeting 25 went from an occupied road sample near the entrance to an unoccupied observation at 28 in the next sample. No sample confirmed arrival at 25. The cause is unknown. No matched start or class-specific route change was demonstrated. The offline road comparison regression suite still passes.
