# BLACK VAULT — asset import shortlist

This list records external assets inspected on 22 December 2026. They are not included in the repository yet; each must be claimed/downloaded by an authorized Epic/Fab or itch.io account, then imported into Unreal.

## Priority 1 — full underground bunker

**Modular Underground Military Bunker & Combat Zone (Full Interior)** — Fab listing:
https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9

The listing is marked free and describes a three-story underground bunker connected to a surface combat area, with command/control room, multi-monitor console, server racks, living quarters, generator room, modular doors and 2K PBR textures. Formats listed: FBX, GLB, glTF and USDZ. Creator: Mustafa Sanduvac.

This is the closest direct starting point for the project's full multi-floor layout. It is not yet imported. Review the Fab license and package contents before using it in a distributed game; do not redistribute the original asset files.

## Priority 2 — modular corridor pieces

**Sci-Fi Corridor Kit LITE — Free Modular Station Pieces** — Fab:
https://www.fab.com/listings/13267114-583c-4f3b-bfdf-1647e97f540d

Also available from the creator's itch.io page:
https://avianda.itch.io/sci-fi-corridor-kit-lite

The free sample contains 10 pieces from a 37-piece kit, with PBR textures up to 2K, emissive/recolourable screen and light details, collision meshes, and FBX format. The creator's listing says the sample is free for personal and commercial projects. It is a useful source for corridor walls, doors, floor and ceiling sections.

## Optional — industrial modular outpost

**Sci-Fi Modular Outpost: Settlement — Free Pack** — Fab:
https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40

The free sample includes modular interior/exterior structures, platforms, stairs, railings, antennas and configurable materials. The creator describes the package as designed for Unreal Engine 5's Nanite and dynamic-lighting pipeline. Use selectively; test performance before bringing the full environment into the project.

## Import and integration procedure

1. Claim the chosen free item through its official listing and download it using the user's authorized account.
2. Keep the downloaded original archive outside the Git repository until its license and contents have been reviewed.
3. In Unreal Engine 5.4, create \`Content/BVAssets/Imported/<PackName>\` and import the FBX/glTF/GLB files and textures there. Preserve the creator's folder structure and attribution/license file.
4. Open the source demo/example map first and confirm scale, collision, materials and lighting before using any mesh in BLACK VAULT.
5. Build a small test room with one wall segment, one door, one floor and one light. Verify player scale and collision, then replace a whole blockout room at a time.
6. Keep gameplay code (doors, lift, consoles and player) separate from imported asset folders. Do not rename source assets until references are stable.
7. Do not commit downloaded asset archives or redistribute original content through GitHub. Commit only original integration code and project-specific configuration where permitted.

## Current status

No external meshes, textures or demo maps from these packages have been downloaded or imported into this repository. The existing branch still uses temporary Unreal Engine BasicShapes. This shortlist is a verified acquisition plan, not a claim that production assets are already present.
