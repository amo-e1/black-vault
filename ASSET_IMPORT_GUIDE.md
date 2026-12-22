# BLACK VAULT — asset import shortlist

Researched on 22 December 2026. None of these packs are included in this repository yet. The user must download/claim the selected assets from their official source before they can be imported into the Unreal project.

## Priority 1 — desert rock and mountain environment (CC0)

**Namaqualand Environment and Asset Pack** — Fab:
https://www.fab.com/listings/295ed897-fe78-4711-a583-d9b80fde554a

Official Poly Haven collection:
https://polyhaven.com/collections/namaqualand

The Fab pack is listed as free and includes 18 rocks/cliffs, 9 small plant species with variants (50 models), 5 large plants with variants (31 models), 10 HDRIs, 5 tileable PBR materials, a landscape material, simple rock collision, LODs/impostors and a demo environment. Poly Haven states its assets are CC0, including commercial use. This collection depicts the South African Namaqualand arid region, not Saudi Arabia; use its geology/rock models selectively and tune the ground palette/vegetation to a sparse Saudi plateau rather than copying its flowers and plant density.

Useful single rock assets:
- Namaqualand Cliff 01: https://polyhaven.com/a/namaqualand_cliff_01
- Namaqualand Cliff 02: https://polyhaven.com/a/namaqualand_cliff_02

Prefer 2K/4K textures and LODs for the target laptop. Do not place many highest-detail cliff meshes in a single view.

## Priority 2 — full underground bunker geometry

**Modular Underground Military Bunker & Combat Zone (Full Interior)** — Fab:
https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9

Fab's search listing showed it as free on the research date. The page describes a three-story underground bunker linked to a fortified surface area, command/control room, multi-monitor console, server racks, living quarters, generator room, hinged doors, and 2K PBR maps. Formats listed: FBX, GLB, glTF and USDZ. Creator: Mustafa Sanduvac.

The listing's purchase panel exposes a license selector; verify the selected license and terms in the user's Fab account before using it in a distributed game. It is not yet imported.

## Priority 3 — modular security corridor kit

**Sci-Fi Corridor Kit LITE — Free Modular Station Pieces** — creator's itch.io page:
https://avianda.itch.io/sci-fi-corridor-kit-lite

Fab mirror:
https://www.fab.com/listings/13267114-583c-4f3b-bfdf-1647e97f540d

The creator offers a free 10-piece sample from a 37-piece PBR modular kit, with collision meshes, 2K textures, FBX/glTF and emissive/recolourable lights/screens, and states that the sample is free for personal and commercial projects. The page discloses AI-assisted procedural creation; decide whether that fits the project's art policy before importing.

## Priority 4 — drivable vehicles with interiors

**Vehicle Variety Pack** — Fab:
https://www.fab.com/listings/dc1ada50-2523-44b1-b0e2-a72d14076fb4

Fab currently lists this pack as part of Unreal Engine's "Free For Life" initiative. It contains five game-ready drivable vehicles with interiors: sports car, hatchback, pickup, SUV and box truck. The listing says the vehicles are kept to a low material count (typically body, undercarriage, interior and windows), making it a promising choice for the garage and surface access road.

The asset is not imported yet. Add it to the user's Fab library and install it into the UE 5.4 project. Then inspect the included vehicle Blueprints and input mapping before wiring BLACK VAULT's enter/exit interaction. Do not assume the Blueprints' input setup matches our project until tested.

## Optional — industrial modular outpost

**Sci-Fi Modular Outpost: Settlement — Free Pack** — Fab:
https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40

A free modular sample with interior/exterior structures, platforms, stairs, railings and configurable materials. Use selected pieces only and profile the target hardware before enabling Nanite or expensive dynamic lighting.

## Automated CC0 rock download and Unreal import

The repository includes two tools for three selected models. Source downloads are stored in `ExternalAssets/PolyHaven` (outside Unreal's watched `Content` folder) so Unreal does not auto-import them before the controlled import step:
- `Tools/windows/download_polyhaven_rocks.ps1` downloads each FBX at 2K by default (with resolution fallback) and its listed texture dependencies.
- `Tools/windows/download_polyhaven_rocks.ps1` also downloads the 2K PBR maps for `gravel_road` and `sand_01` (diffuse, DirectX normal, roughness, and AO when available).
- `Tools/unreal/import_polyhaven_rocks.py` imports the downloaded FBX models and texture maps into `/Game/BVAssets/External/PolyHaven` through the Unreal Editor.

From the repository root in Windows PowerShell 5.1:
```powershell
.\Tools\windows\download_polyhaven_rocks.ps1
```
Optional: `-Resolution 1k`, `-Resolution 4k` or `-Resolution 8k`. The downloader uses a project-specific User-Agent, retries downloads, preserves dependency paths and rejects unsafe relative paths. It writes a local Poly Haven credit manifest.

Then open the UE 5.4 project, enable the Python Editor Script Plugin, and run `Tools/unreal/import_polyhaven_rocks.py` from the Python console or Execute Python Script. Finally run `Tools/unreal/create_facility_materials.py` to connect the imported PBR maps to `M_BV_GravelRoad` and `M_BV_DesertGround`. Review the imported meshes, scale, materials, collision and LODs before placing them in the world.

The downloaded source files live under `ExternalAssets/PolyHaven` and are excluded from Git. The gravel road material uses about 26 x 2.5 UV tiling, and the sand apron about 70 x 105; verify repetition scale visually in Unreal. The access road also has 16cm kerbs, reflective bollards outside the vehicle envelope, and two non-blocking camera housings mounted inside the tunnel. The downloader verifies API-provided MD5 checksums when available. The Unreal importer combines each FBX into one deterministic StaticMesh named after its asset ID, matching the C++ entrance references (for example `namaqualand_cliff_01.namaqualand_cliff_01`). It also writes `POLYHAVEN_IMPORTED_MESH_PATHS.txt` with the exact generated StaticMesh object paths. No external model binaries are committed by these tools. The HUD displays a small persistent Poly Haven CC0 environment-asset credit. Keep the full creator/source details in the game's credits and project notices as well.

## Import and integration procedure

1. Download only the first-slice assets needed: rock/cliff kit, one corridor kit and (after checking its license) the bunker package.
2. Keep original archives outside the Git repository; do not commit or redistribute creator archives.
3. In Unreal Engine 5.4, create \`Content/BVAssets/Imported/<PackName>\` and import the FBX/glTF/GLB files and textures there. Preserve creator folders and license/attribution files.
4. Open the package's own demo scene first. Confirm real-world scale, collision, normals, LODs and materials before using any mesh in BLACK VAULT.
5. Build a test scene with one cliff, one ground surface, one corridor module, one door and one light. Check collision and frame time, then replace one greybox room at a time.
6. Keep gameplay code (player, door, lift, consoles) separate from imported asset folders. Avoid renaming source assets until references are stable.
7. Use 2K textures, generated LODs, instancing and static/baked lighting for the low-end profile. Reserve the highest quality tier for capable hardware.
8. Do not rip or redistribute GTA/Rockstar assets. GTA V is a quality/design reference, not an asset source.

## Current status

No external meshes, textures or demo maps are included in this repository yet. The downloader/import scripts are ready but have not been run on the user's Windows machine; current architecture and props still use temporary Unreal Engine BasicShapes until these files are downloaded and imported.
