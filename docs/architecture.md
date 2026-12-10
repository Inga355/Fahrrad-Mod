# Architecture

The PoC consists of the vehicle definition in `mod/script.ini`, the local assembler in `tools/Build-TestBicycle.ps1`, and the separately generated Workshop WIP registration. The stable vehicle folder `test_bicycle` sits under the game-generated item ID. The assembler reads assets from the game and writes a disposable payload under `out/`. The installed game owns routing, ownership, parking, service, and save serialization.

The production design should retain a classic data module for historical models and ordinary private vehicle mechanics as long as it meets the acceptance tests. Treat the current donor power, market, and model footprint as experimental controls. Store owned art separately from generated donor assets. Preserve item and vehicle identifiers across updates and introduce new variants under new identifiers when migration is uncertain.

Add buildings in a separate content module. Bicycle shops and stands can first reuse dealer and parking behavior. Bicycle factories should first use verified road vehicle production and distribution. Validate ordinary cars alongside bicycle-only stock and any later restrictions.

Treat rubber as an optional economy module with a stable resource identity. Define customs import/export, storage, transport and save round-tripping before integrating vehicle production inputs. Coal-based Buna works and Russian dandelion cultivation can then offer different upstream routes into the same validated rubber resource. Keep each route independently testable. Validate recipe switching before combining them within one building.

Keep any future native extension optional and version-scoped. Require explicit executable compatibility and a supported way to identify bicycle definitions. On an unsupported build, leave the base simulation untouched and explain the missing capability. Test add, update, reload and rollback on copied saves before publishing a version-dependent extension. Evaluate cycleways separately because they affect pathfinding, lane access, junctions and save compatibility across the whole road system.

## Private bicycle destination selection

The selected vehicle is `test_bicycle_0kw_22` at 22 km/h, 0 kW and 20 kg. Ship it as standalone Workshop content with stable identifiers. The project requires control over any code enforcing bicycle range, including its loading mechanism. Third-party plugins can inform research. Runtime dependencies on them are excluded.

The proposed default is 1,200 m of routed road distance per automatic leg from the bicycle's current parking lot. Identify bicycle definitions by stable Workshop item and vehicle identifiers. At candidate selection, reuse the engine's parking connection distance. Skip an over-distance destination and allow the engine to select the next eligible candidate or continue with its normal alternative transport logic. Preserve homebound trips, existing parking reservations and ordinary car selection. Apply the rule while considering a trip, before reserving the destination or starting the journey.

The game stores shared parking connections in the save. Keep those connections intact and keep the policy stateless. Static inspection identified three candidate loops with access paths to the vehicle and stored route length. Use one shared decision rule across verified selection paths. For an eligible bicycle, skip an ordinary outbound candidate only when its valid route length exceeds 1,200 m. Delegate unknown identities, invalid data and home returns to stock behavior. Decide separately whether to require a short route home when planning intermediate stops. [Local selection analysis](technical_analysis.md#local-destination-selection-analysis)

The installed scripting reference exposes building positions through `Building.vPosition`. Horizontal coordinates allow a straight-line estimate if route distance is unavailable at selection. A river crossing or one-way detour can make a short straight-line trip exceed the road budget. Both metrics require a way to reject a candidate before commitment.

Validate the candidate loops with a project-owned diagnostic build before enabling filtering. Check the executable and all required sites before activating any changes. Disable the entire extension on a mismatch. Stock routing is the fallback when the extension is disabled. Code executing inside the game can still crash that session. Keep saves independent of the extension so users can restart with the standalone vehicle. Agree on native deployment before implementation.

### Diagnostic boundary

The optional [observer](../tools/ParkingProbe.cpp) runs outside the game and is independent of the Workshop item. It temporarily uses all four x64 hardware breakpoint slots per thread. Keep it separate from any future enforcement mechanism. Debugger stalls and build-specific offsets make continuous use undesirable. All three sites expose model and distance live. Site 2 has Fiat evidence during education search. Bicycle participation there and home identification remain open. No deployment mechanism or permanent patch has been selected.
