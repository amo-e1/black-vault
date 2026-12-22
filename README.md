# BLACK VAULT | Unreal Engine rebuild

This branch (`ue5-rebuild`) begins the native Unreal Engine rebuild. It is intentionally isolated from `main`: the existing browser version, Railway deployment and backup branch are not modified.

## Creative direction
A first-person underground facility simulation with a concealed Saudi desert/mountain approach, layered security, connected operational wings, glass access doors, elevators, a vehicle bay and a controllable vehicle. The target is grounded, cinematic realism inspired by the environmental variety, believable scale and readable world design of large open-world games—not a direct copy of GTA assets or maps.

## Reference research
- **GTA V environment reference:** Rockstar's official screenshot archive is a visual reference for landscape composition, lighting and environmental storytelling: https://www.rockstargames.com/newswire/article/o349k552514831/new-grand-theft-auto-v-screenshots.html
- **Free industrial corridor kit:** Fab's Sci-Fi Modular Corridor Environment Pack lists 27 meshes, 28 materials, 105 textures and day/night lighting setups: https://www.fab.com/listings/a91a52e7-2233-49a9-9d2a-82a18bcb3823
- **Free outpost sample:** Fab's Sci-Fi Modular Outpost free pack includes modular interiors/exteriors, customizable materials and supporting props: https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40
- **Underground bunker reference asset:** Fab lists a multi-level underground bunker with command, living and generator rooms; this is a separate downloadable asset, not yet imported: https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9
- **Engine workflow:** Epic's First Person template provides a playable baseline, while Lumen and Nanite are UE5 rendering systems for dynamic lighting/reflections and detailed geometry: https://dev.epicgames.com/documentation/en-us/unreal-engine/first-person-template and https://www.unrealengine.com/unreal-engine-5

These are reference leads, not assets already included in this repository. Fab downloads and license terms must be checked in the user's Epic account before use.

## Implemented foundation
- Native Unreal C++ project structure, associated with UE 5.4.
- First-person character, mouse look, WASD and arrow-key movement, sprint.
- E-key interaction trace and paired sliding glass panels that move independently.
- A larger facility blockout with perimeter, north/south secure wings, access gaps, ceiling structure and point-light layout.
- A defined player start so the first playable test can launch.

## Honest status
This is the **first native-engine foundation**, not a finished game and not yet photorealistic. The facility shell is currently a navigation blockout using engine primitives. The next production pass must replace the blockout with real modular architectural meshes and PBR materials, then add room-specific props, signage, sound, multi-floor elevator logic and a properly rigged Chaos vehicle. Those require actual Unreal assets and in-editor validation; this repository does not pretend they already exist.

## Open on Windows
1. Install Unreal Engine 5.4 or newer from Epic Games Launcher.
2. Clone this repository and switch to branch `ue5-rebuild`.
3. Open `BlackVault.uproject`; let Unreal generate project files and compile the C++ module.
4. Press Play. Controls: WASD / arrows to move, mouse to look, Shift to sprint, E to interact with the sliding door.

## Performance reality
The previously reported laptop is a Ryzen 5 3500U with integrated Radeon Vega graphics, and the last reported free space on C: was about 1.09 GB. UE5 editor and high-end rendering may be impractical until storage is cleared and RAM is confirmed. Keep the project and derived-data cache on D: where possible, use low scalability initially, and do not expect GTA-level graphics to run smoothly on that hardware.

## Deployment
Railway hosts the legacy browser prototype on `main`. It does not run an Unreal Engine game build. The native project must be opened and compiled in Unreal on Windows.
