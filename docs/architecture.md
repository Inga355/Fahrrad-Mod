# Architecture

The PoC consists of the vehicle definition in `mod/script.ini`, the local assembler in `tools/Build-TestBicycle.ps1`, and the separately generated Workshop WIP registration. The stable vehicle folder `test_bicycle` sits under the game-generated item ID. The assembler reads assets from the game and writes a disposable payload under `out/`. The installed game owns routing, ownership, parking, service, and save serialization.

The production design should retain a classic data module for historical models and ordinary private vehicle mechanics as long as it meets the acceptance tests. Treat the current donor power, market, and model footprint as experimental controls. Store owned art separately from generated donor assets. Preserve item and vehicle identifiers across updates and introduce new variants under new identifiers when migration is uncertain.

Add buildings in a separate content module. Bicycle shops and stands can first reuse dealer and parking behavior. Bicycle factories should first use verified road vehicle production and distribution. Validate ordinary cars alongside bicycle-only stock and any later restrictions.

Treat rubber as an optional economy module with a stable resource identity. Define customs import/export, storage, transport and save round-tripping before integrating vehicle production inputs. Coal-based Buna works and Russian dandelion cultivation can then offer different upstream routes into the same validated rubber resource. Keep each route independently testable. Validate recipe switching before combining them within one building.

Keep any future native extension optional and version-scoped. Require explicit executable compatibility and a supported way to identify bicycle definitions. On an unsupported build, leave the base simulation untouched and explain the missing capability. Test add, update, reload and rollback on copied saves before publishing a version-dependent extension. Evaluate cycleways separately because they affect pathfinding, lane access, junctions and save compatibility across the whole road system.

## Private bicycle destination selection

Use the 22 km/h, 0 kW, 20 kg vehicle definition as the proposed starting point. Configure speed in the Workshop vehicle data. Keep the distance policy in a separate extension so that the vehicle can still load as a normal private vehicle when the extension is absent.

The proposed default is 1,200 m of routed road distance per automatic leg from the bicycle's current parking lot. Identify bicycle definitions by stable Workshop item and vehicle identifiers. At candidate selection, reuse the engine's parking connection distance. Skip an over-distance destination and allow the engine to select the next eligible candidate or continue with its normal alternative transport logic. Preserve homebound trips, existing parking reservations and ordinary car selection. Apply the rule while considering a trip, before reserving the destination or starting the journey.

The game stores shared parking connections in the save. Keep those connections intact and keep the policy stateless. The selection hook and the availability of the required inputs at that hook still need verification on 1.2.0.9. A native implementation depends on finding that point and verifying compatibility for the exact executable. [Upstream parking connection analysis](https://github.com/MaxLegend/TesmioLoader/blob/master/docs/12-walking.md)
