# BLACK VAULT — asset acquisition plan

The rule for this project is simple: primitive geometry is for measuring and testing routes only. It must not be presented as finished visual art.

## Verified asset candidates (checked 22 December 2026)

1. **Namaqualand Environment and Asset Pack** — Fab lists it as free; includes 18 rocks/cliffs, arid plants, HDRIs, PBR materials, LODs and a sample environment. Poly Haven's official license is CC0, including commercial use. Its South African landscape is an asset source, not a Saudi location reference; selectively reuse rock formations and rework the palette/plant density. https://www.fab.com/listings/295ed897-fe78-4711-a583-d9b80fde554a and https://polyhaven.com/collections/namaqualand
2. **Modular Underground Military Bunker & Combat Zone (Full Interior)** — Fab search listing displayed it as free; three underground floors with command room, screens, server racks, living quarters and generator room. Verify the license selector in the user's Fab account before production use. https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9
3. **Sci-Fi Corridor Kit LITE** — free 10-piece sample from a 37-piece modular PBR kit, with collision and 2K textures. Creator states personal/commercial use is allowed; listing discloses AI-assisted procedural creation. https://avianda.itch.io/sci-fi-corridor-kit-lite
4. **Vehicle Variety Pack** — Fab's Free For Life initiative lists five drivable vehicles with interiors: sports car, hatchback, pickup, SUV and box truck; low material count. Not imported yet. https://www.fab.com/listings/dc1ada50-2523-44b1-b0e2-a72d14076fb4
5. **Sci-Fi Modular Outpost: Settlement — Free Pack** — modular interior/exterior sample with platforms, stairs, railings and materials. https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40

See [ASSET_IMPORT_GUIDE.md](ASSET_IMPORT_GUIDE.md) for formats, license cautions and import steps. None of these binaries are in the Git repo yet.

## Priority asset categories

1. Surface environment: arid rock formations, layered cliff faces, gravel road, sand/dust, restrained scrub vegetation and distant haze.
2. Concealed entrance: rock camouflage, reinforced blast door, retaining concrete, drainage, security cameras and a two-stage airlock.
3. Underground architecture: modular concrete/metal wall-floor-ceiling kits, trims, service trays and structural beams.
4. Facility props: server racks, monitors, consoles, cable trays, HVAC, generators, lab/medical equipment and lockers.
5. Vehicle: use the Vehicle Variety Pack as the first candidate; connect its supplied drivable Blueprint after import and verify cockpit, wheels, physics and input mapping.
6. Audio: ventilation, electrical hum, door motors, elevator, machinery, footsteps, alarms and vehicle audio.

## Sourcing rules

- Prefer official Fab, Epic/Quixel or CC0 Poly Haven sources.
- Verify the license selector and current terms before download/use in a packaged game.
- Record source URL, creator, license and import date for every asset.
- Check engine compatibility, file size, texture resolution, collisions, LOD/Nanite support and frame time.
- Never rip or redistribute GTA/Rockstar game files.
- Do not import huge packs before the first polished entrance/airlock vertical slice is stable.

## Performance tiers

High-end: Nanite/Lumen only where supported and measured, higher-resolution textures, richer dynamic lighting.
Mid/low: standard LODs, 2K textures, static/baked lighting, instancing, reduced shadows and fewer dynamic lights.
Measure frame time and memory on the actual target device; do not promise AAA settings on integrated graphics.
