# BLACK VAULT — asset acquisition plan

Use real, legally usable game assets rather than presenting primitive cubes as finished art.

## Verified free asset candidates (checked 22 December 2026)

1. **Modular Underground Military Bunker & Combat Zone (Full Interior)** — Fab listing marks it free. Describes a surface combat area linked to a three-story underground bunker, with command/control, multi-monitor console, server racks, living quarters, generator room, doors and 2K PBR. Formats include FBX, GLB, glTF and USDZ. https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9
2. **Sci-Fi Corridor Kit LITE** — free 10-piece sample from a 37-piece modular PBR kit. Includes collision and 2K textures, FBX. The creator states free for personal and commercial projects. https://www.fab.com/listings/13267114-583c-4f3b-bfdf-1647e97f540d
3. **Sci-Fi Modular Outpost: Settlement — Free Pack** — free modular structures with interiors/exteriors, platforms, stairs, railings and customizable materials. Uses UE5 Nanite/dynamic lighting; profile performance before wide use. https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40

See [ASSET_IMPORT_GUIDE.md](ASSET_IMPORT_GUIDE.md) for import and integration steps. These packs are not yet part of this repository; the user must claim/download them through the official storefront.

## Priority asset categories
1. Modular underground architecture: concrete wall/floor/ceiling kits, trims and structural beams.
2. Security architecture: reinforced glass, access readers, turnstiles, cameras and blast-door mechanisms.
3. Facility props: server racks, monitors, consoles, cable trays, HVAC, generators, medical and laboratory equipment.
4. Surface environment: Saudi desert terrain, rocky mountain formations, gravel road, scrub vegetation and dust.
5. Vehicle: complete licensed vehicle asset with cockpit/interior, wheel meshes and compatible physics.
6. Audio: ventilation, electrical hum, door motors, elevator, machinery, footsteps and vehicle audio.

## Sourcing rules
- Prefer Epic/Fab free assets and Quixel Megascans where the current license permits the intended use.
- Check license, engine compatibility, file size, texture resolution and LOD/Nanite setup before import.
- Record source URL, creator, license and import date for every asset.
- Never rip or redistribute GTA/Rockstar game files. GTA V is a quality/design reference, not an asset source.
- Do not import a huge environment pack before the first playable slice is stable. Start with a polished entrance/airlock and a modular interior kit.

## Performance tiers
High-end: Nanite/Lumen where supported, high-resolution textures and dense lighting.
Mid/low: conventional LODs, baked/static lighting where appropriate, reduced shadow cost, smaller textures and fewer dynamic lights.
Validate frame time and memory on the actual target device; do not promise cinematic settings on integrated graphics without measurement.
