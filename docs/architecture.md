# Architecture

The PoC consists of the vehicle definition in `mod/script.ini`, the local assembler in `tools/Build-TestBicycle.ps1`, and the separately generated Workshop WIP registration. The stable vehicle folder `test_bicycle` sits under the game-generated item ID. The assembler reads assets from the game and writes a disposable payload under `out/`. The installed game owns routing, ownership, parking, service, and save serialization.

The production design should retain a classic data module for historical models and ordinary private vehicle mechanics as long as it meets the acceptance tests. Treat the current donor power, market, and model footprint as experimental controls. Store owned art separately from generated donor assets. Preserve item and vehicle identifiers across updates and introduce new variants under new identifiers when migration is uncertain.

Add buildings in a separate content module. Bicycle shops and stands can first reuse dealer and parking behavior. Bicycle factories should first use verified road vehicle production and distribution. Validate ordinary cars alongside bicycle-only stock and any later restrictions.

Treat rubber as an optional economy module with a stable resource identity. Define customs import/export, storage, transport and save round-tripping before integrating vehicle production inputs. Coal-based Buna works and Russian dandelion cultivation can then offer different upstream routes into the same validated rubber resource. Keep each route independently testable. Validate recipe switching before combining them within one building.

Keep any future native extension optional and version-scoped. Require explicit executable compatibility and a supported way to identify bicycle definitions. On an unsupported build, leave the base simulation untouched and explain the missing capability. Test add, update, reload and rollback on copied saves before publishing a version-dependent extension. Evaluate cycleways separately because they affect pathfinding, lane access, junctions and save compatibility across the whole road system.

## Private bicycle destination selection

The selected vehicle is `test_bicycle_0kw_22` at 22 km/h, 0 kW and 20 kg. Ship it as standalone Workshop content with stable identifiers. The project requires control over any code enforcing bicycle range, including its loading mechanism. Third-party plugins can inform research. Runtime dependencies on them are excluded.

The experimental limit is 1,200 m of routed road distance per automatic leg from the bicycle's current parking lot. Identify bicycle definitions by stable Workshop item and vehicle identifiers. At candidate selection, reuse the engine's parking connection distance. Skip an over-distance destination and allow the engine to select the next eligible candidate or continue with its normal alternative transport logic. Preserve homebound trips, existing parking reservations and ordinary car selection. Apply the rule while considering a trip, before reserving the destination or starting the journey.

The game stores shared parking connections in the save. Keep those connections intact and keep the policy stateless. Static inspection identified three candidate loops with access paths to the vehicle and stored route length. Use one shared decision rule across verified selection paths. For an eligible bicycle, skip an ordinary outbound candidate only when its valid route length exceeds 1,200 m. Delegate unknown identities, invalid data and home returns to stock behavior. Decide separately whether to require a short route home when planning intermediate stops. [Local selection analysis](technical_analysis.md#local-destination-selection-analysis)

The installed scripting reference exposes building positions through `Building.vPosition`. Horizontal coordinates allow a straight-line estimate if route distance is unavailable at selection. A river crossing or one-way detour can make a short straight-line trip exceed the road budget. Both metrics require a way to reject a candidate before commitment.

### Optional Windows runtime

The project-owned ParkingProbe defaults to observation. The explicit --limit mode shares the verified debugger lifecycle and uses the pure rule in BicycleRange.h. It intercepts the first conditional rejection in each of the three known loops. On a matching over-limit candidate it changes only the next instruction address for selection, reusing the game's loop increment. The fourth breakpoint observes downstream destination arguments. No injected library, executable patch, connection edit, per-tick scan or persistent log is needed. A debugger stops game threads during events, so measure overhead before considering large saves.

Require an exact executable hash, instruction matches and verified branch destinations. Revalidate each game update separately. Leave unrecognized models, unreadable records and the provisional reserved destination under game control. The cap applies to each candidate from the current lot. It does not prevent a chain of short legs or modify existing orders. A return may exceed the cap. See [live tests](test_results.md#active-bicycle-range-filter).

The bounded session is a development tool. Keep the Workshop item independently loadable. Stop the helper to restore ordinary future searches. Earlier decisions may remain in saves. Use the original disposable baseline for a clean comparison. Distribution, automatic startup and longer sessions require separate review.

Keep household transport optional on the same one-seat vehicle. The family experiment observes stock behavior. The trip experiment delays the existing filter until a remote bicycle is observed. Both use bounded in-memory samples and require no save migration.

## Parking access experiment

Keep the access decision in `tools/ParkingAccess.h` independent of debugger offsets. The current allowlist shares the exact bicycle identifier with the range rule. An ordinary lot remains mixed. An existing home return stays eligible to avoid stranding a vehicle. Unknown or invalid context leaves the game in control. A recognized non-bicycle model is excluded from new selection at the experimental lot.

Combined mode resolves the exact building definition on each candidate. Only the older single-lot experiment needs a map ID. The local fixture uses stock geometry so it remains usable when the helper stops. Keep existing reservations intact. A published asset would need its own registered identifier and a compatibility plan for existing saves.

Four hardware slots cover two early searches, shared final ranking and dealer home allocation. The latter checks access only. Final ranking repeats the directional range check for the actual candidate. The early education search has no dedicated slot here. Validate fallback when no eligible lot survives before wider deployment. Bounded diagnostic samples never determine eligibility.

## Dealer stock

Separate the source dealer rule from destination parking. An exact dealer definition restricts automatic citizen handover to the same registered model used by range and parking. Ordinary dealers remain mixed. Skip incompatible stock before selection so later bicycles remain reachable. Recheck the dealer during home allocation. Keep inventory, prices, buyer priority, reservations and movement under game control.

The combined helper temporarily reuses two hardware slots on the individual thread during synchronous dealer processing. The common exit restores the normal search layout. This depends on the pinned control flow. Revalidate exits, nesting and timing after updates. No persistent policy is written to the save. Preventing unsuitable imports and handling load transitions are separate release requirements.

## Paused purchase experiment

The four hardware breakpoint slots are already occupied during simulation. The explicit --catalog mode assigns slot 2 (zero-based) to catalog construction across threads, replacing the secondary early trip check. Final ranking and dealer handover remain armed. Pause manually for the whole experiment. The helper cannot enforce pause. Retain this legacy mode only for comparison. Reopen purchase dialogs across mode changes. The stock game owns sorting, prices, payment and inventory.

## Unified session

The launcher selects --unified with no timer. Window ownership is resolved for the target process at each attachment. Missing or ambiguous visible owner threads prevent startup. The window thread keeps both early searches. Other threads use the third hardware slot for the catalog. All threads keep the first early search, final ranking and dealer logic including its temporary slot changes. New threads use the same mapping. Window thread exit ends the session. No software breakpoints, injected module, file patch or external loader are required.

This relies on observed scheduling. A catalog on the window thread or a secondary search on a worker would escape that check. The helper cannot detect every such change. Revalidate on other installations. Detach before switching saves.
