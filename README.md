# BLACK VAULT | Unreal Engine rebuild

This branch (\`ue5-rebuild\`) is the native Unreal Engine project. It is isolated from \`main\`: the existing browser prototype, Railway deployment, and backup branch are not modified.

## Implemented code foundation

- Unreal Engine 5.4 C++ project and first-person player.
- WASD and arrow-key movement, mouse look, sprint, E interaction, crosshair and interaction prompt.
- Three-level underground greybox with a 6m central corridor, 6m floor-to-floor spacing (5.4m clear height), secure wings and function-zoned rooms.
- Exterior mountain approach with a 38m covered service tunnel and two mutually interlocked gates (one must fully close before the other opens), procedural desert terrain with flanking ridges, optional CC0 cliff meshes, gravel access road, exterior CCTV feed and an outside player start.
- Near full-shaft cargo elevator cabin with moving roof/walls, cabin light, a G/01/02 selector inside the car, a large floor/destination indicator, G/01/02 buttons with green current-floor, amber destination and cyan idle lights, and individually power-gated controls, three 6m-spaced floor stops and landing safety gates.
- Proximity-opening sliding doors with manual E override; global security lockdown.
- Collectible security keycard in the lower intake corridor; a restricted Level 2 east-side research door rejects access until the card is collected, with a physical reader and amber/green/red status light.
- Facility power, backup generator, ventilation fans, recessed linear ceiling diffusers, emergency lights in both facility corridors and the mountain access tunnel, plus flashing alarm controls; every control console has a red/green/amber status lamp and a matching emissive lens that changes colour. server and research equipment screens remain powered from the backup circuit when the separate critical-equipment breaker is enabled. The breaker can also shut those screens and status lights down independently.
- Command-room monitor wall uses four live low-resolution SceneCapture feeds and can be switched on/off.
- Operations room includes four server cabinets with emissive status panels; the research room has instrument benches/cabinets; crew support has bunks and personal lockers; maintenance has tool storage.
- Optional original material set: matte concrete, dark industrial metal, translucent tinted glass and emissive screen surfaces. Run `Tools/unreal/create_facility_materials.py` in Unreal Editor to create and apply them on the next launch.
- Decorative missile display props can be shown/hidden.
- Vehicle bay with configurable vehicle-Pawn entry, F-key exit, persistent parked vehicle and E-to-re-enter flow (requires importing and linking a vehicle Blueprint).

## Current visual/gameplay limits

This is not GTA V, not photorealistic and not a finished playable release. Most architecture, doors, consoles, screens, cabin and display models still use temporary Unreal BasicShapes. Door/cabin panels are opaque; CCTV feeds require the editor-generated M_BV_CCTV material; missile objects are static display props only. The vehicle bay is interactive, but no car asset is imported yet. The entrance and tunnel are generated in code; optional rock meshes appear only after the Poly Haven download/import steps. The exterior now has a single low-cost procedural terrain mesh with flanking mountain shoulders and a flattened service-road corridor. It is an original greybox height profile, not scanned photoreal geology. An imported vehicle, final props, animation and sound remain unfinished. The free-for-life Vehicle Variety Pack is documented as the planned vehicle source but has not been added to the project. The garage now has a vehicle bay and generic enter/exit possession code. The spawned car remains in the world after exit; aim at it and press E to re-enter instead of spawning a second copy. After importing a vehicle Pawn Blueprint, set `VehiclePawnClass` under `[/Script/BlackVault.BVVehicleBay]` in `Config/DefaultGame.ini`; press E at the bay to enter and F to exit. Exit checks for a floor and clear capsule space at four positions around the vehicle; if all are blocked, the player stays in the vehicle.

## Free production-asset leads

- [ASSET_IMPORT_GUIDE.md](ASSET_IMPORT_GUIDE.md): CC0 desert rocks, free bunker/corridor leads and import steps.
- [ASSET_PLAN.md](ASSET_PLAN.md): art direction, licensing and performance tiers.
- `Tools/windows/download_polyhaven_rocks.ps1` and `Tools/unreal/import_polyhaven_rocks.py`: download CC0 rocks at 2K and import them into Unreal.

The HUD displays a small persistent Poly Haven CC0 environment-asset credit to satisfy the public API attribution requirement. The external packs are not yet imported. Run `Tools\\windows\\download_polyhaven_rocks.ps1` in PowerShell, then `Tools/unreal/import_polyhaven_rocks.py` in the Unreal Editor to download and import the selected CC0 cliff/boulder models. Source files stay outside `Content` in `ExternalAssets/PolyHaven` and are verified against API MD5 values when supplied. The import script records exact mesh object paths in `POLYHAVEN_IMPORTED_MESH_PATHS.txt` so later entrance assembly can reference the real imported assets. The four command-room monitors have live SceneCapture components in code. Run `Tools/unreal/create_cctv_material.py` and `Tools/unreal/create_facility_materials.py` in Unreal Editor after enabling the Python Editor Script Plugin to generate the live CCTV and facility materials.

## Build and validation

Run \`python Tools/validate_facility_layout.py\` for the offline dimension check. This does not replace an Unreal build.
On Windows with Unreal Engine 5.4 and Visual Studio C++ tools installed, run \`Tools/build_ue54.ps1\` (or pass \`-EngineRoot 'D:\Epic Games\UE_5.4'\`) to compile the editor target.

**This environment does not have Unreal Editor or UnrealBuildTool available.** Therefore no C++ compile or in-editor Play test has been completed. GitHub Actions deploys only the legacy browser site from \`main\`; it does not compile Unreal. Railway does not run this native Unreal project.

## Open in Unreal

1. Install Unreal Engine 5.4 and Visual Studio 2022 with the C++ game development workload.
2. Clone the repository and check out \`ue5-rebuild\`.
3. Open \`BlackVault.uproject\` in Unreal Engine 5.4.
4. Generate project files if prompted, compile, then press Play.
5. Controls: WASD / arrows to move, mouse to look, Shift to sprint, E to interact, F to exit a vehicle; press E on G, 01 or 02 inside the lift to select a floor.

The previously reported Ryzen 5 3500U / integrated Vega laptop and near-full C: drive may limit editor performance and installation space. Install UE and keep Derived Data Cache/project data on D: where possible; start with the low-cost profile and do not expect GTA-level graphics or smooth Nanite/Lumen on that hardware without measurement.

## Deployment

Railway serves the legacy browser prototype on \`main\`. The native Unreal game must be compiled and packaged through Unreal on Windows.
