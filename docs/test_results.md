# Test results

## Observed results

| Check | Evidence | Status |
| --- | --- | --- |
| Install identification | Steam manifest build 26953348 and existing game log v1.2.0.9 | Practically tested and confirmed |
| Local build | Builder generated the seven expected payload files from the installed Fiat 126 and the project script | Practically tested and confirmed |
| Workshop packaging | The game created and listed a private Test Bicycle WIP entry. The local payload and its registration directive were verified on disk. Catalog discovery is still a separate check. | Practically tested and confirmed |
| Gameplay | The game main menu was reached via Steam. A fresh 1980 republic was started with Buildings + Vehicles energy management, which explicitly enables fuel consumption. The game confirmed creation of the local save `Bicycle Fuel Test`, and its files were verified on disk. The save is an empty baseline. Depot placement attempts were rejected with an infrastructure error, so vehicle catalog presence, purchase, and fuel measurements remain unverified. | Further investigation required |

## Reproducible game test

Follow the [local packaging instructions](../README.md#build-and-load-locally). Start a new sandbox republic with fuel and vehicle availability enabled, realistic mode off for quick construction, and enough rubles and dollars for controls. Select 1930 with Early Start when available. Use a later start to exercise behavior if the 1930 start is unavailable, and record the date check as pending. Disable unrelated Workshop items where possible. Record game version, settings, WIP ID and the script variant. Save as `Soviet Bicycles PoC - Baseline`.

Build a staffed dealer and a residential lot with eligible residents. Use separate parking lots within walking distance of residences, a staffed workplace, and a stocked store. Design the settlement so the remote workplace and store are outside walking coverage of the residences but the parking lots are connected by a short road, ideally 0.6 to 1.5 km. Avoid alternative transit on the test route. Include a straight passing section and an intersection with a side road. Provide an operating fuel station for the positive control. Use a second sandbox save dated 1972 or later for the Fiat control if era restrictions prevent both vehicles from coexisting in the 1930 trial.

Each case below awaits a local gameplay run. Record pass, fail or blocked with a screenshot or observed value and the save name.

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

If fuel is consumed, repeat the same route with only the consumption entry omitted before changing propulsion or considering native extensions. Keep the baseline save and record which variant created each follow-up save.
