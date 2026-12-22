# BLACK VAULT | Unreal Engine rebuild

This branch (\`ue5-rebuild\`) is the native Unreal Engine project. It is isolated from \`main\`: the existing browser prototype, Railway deployment, and backup branch are not modified.

## Creative direction

A first-person underground facility simulation with a concealed Saudi desert/mountain approach, layered security, connected operations wings, multi-floor access, control rooms, a vehicle bay, and a controllable vehicle. The target is grounded, cinematic realism inspired by the scale and environmental detail of large open-world games—not a direct copy of GTA assets, maps, or proprietary content.

## Implemented code foundation

- Unreal Engine 5.4 C++ project structure and first-person character.
- WASD and arrow-key movement, mouse look, sprint, and E-key interaction.
- Three-level facility greybox with a central circulation spine, secure wings, and an open elevator shaft.
- Elevator platform with a landing call panel on each floor, an in-car next-floor panel, and movement-base support for a character standing on it.
- Landing safety gates that remain locked while the lift is away or moving.
- Sliding access doors that open on approach and can be manually held open.
- Global security lockdown that locks the sliding doors.
- Facility lighting power switch.
- Command-centre monitor panels with camera-position labels that can be shown or hidden.
- Decorative missile display models that can be shown or hidden.

## What is still placeholder or not implemented

This is not GTA V, not photorealistic, and not yet a finished playable release. The architecture, doors, consoles, screens, lift car, and display models still use Unreal Engine BasicShapes. Door panels are opaque; monitor labels are not live camera feeds; the missile models are display props only. The concealed mountain entrance, production materials, detailed room props, real vehicle/garage interaction, animations, sound, and final art pass are not yet complete.

## External asset leads

These are reference leads, not assets already included in this repository. Check the current Fab listing and license terms in the user's Epic account before importing:
- Sci-Fi Modular Corridor Environment Pack: https://www.fab.com/listings/a91a52e7-2233-49a9-9d2a-82a18bcb3823
- Sci-Fi Modular Outpost: https://www.fab.com/listings/91fba78b-82b7-4096-a537-74d322171c40
- Multi-level underground bunker: https://www.fab.com/listings/a6e79e22-3370-4f94-8739-3344dde51bb9

## Validation status

The current source changes have been committed to GitHub, but this environment does not have Unreal Editor or UnrealBuildTool available. The C++ project has therefore **not** been compiled or played in-editor. The repository's current GitHub Actions workflow deploys the legacy browser site from \`main\`; it does not compile Unreal. The next necessary check is a UE 5.4 editor build, followed by testing movement, doors, all elevator landings, and console controls.

## Open on Windows

1. Install Unreal Engine 5.4 from Epic Games Launcher.
2. Clone the repository and switch to \`ue5-rebuild\`.
3. Open \`BlackVault.uproject\`, allow project-file generation, and compile the C++ module.
4. Press Play. Controls: WASD / arrows to move, mouse to look, Shift to sprint, E to interact.

## Performance reality

The previously reported laptop is a Ryzen 5 3500U with integrated Radeon Vega graphics, and the last reported free space on C: was about 1.09 GB. UE5 editor and high-end rendering may be impractical until storage is cleared and RAM is confirmed. Keep the project and derived-data cache on D: where possible, start with low scalability, and do not expect GTA-level graphics to run smoothly on that hardware.

## Deployment

Railway currently serves the legacy browser prototype on \`main\`. It does not run the native Unreal Engine project. The native game needs to be opened, compiled, and packaged through Unreal on Windows.
