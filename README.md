# BLACK VAULT | Unreal Engine rebuild

This branch (`ue5-rebuild`) begins the native Unreal Engine rebuild. It is intentionally isolated from `main`: the existing browser version, Railway deployment and backup branch are not modified.

## Direction
A first-person underground facility simulation with a concealed desert/mountain approach, layered security, connected operational wings, glass access doors, elevators, a vehicle bay and a controllable vehicle. The target is grounded, cinematic realism—not a browser-made collection of primitive corridors.

## Implemented foundation
- Native Unreal C++ project structure, associated with UE 5.4.
- First-person character, mouse look, WASD and arrow-key movement, sprint.
- E-key interaction trace and an animated sliding-door actor.
- Runtime facility-scale blockout and a defined player start so the first playable test can launch.

## Honest status
This is the **first native-engine foundation**, not a finished game and not yet photorealistic. The facility shell is currently a navigation blockout using engine primitives. The next major production work is the actual art pass: high-quality modular architecture, glass/metal materials, physically based surface detail, cinematic lighting, signage, sound, elevators and a properly rigged drivable vehicle. Those require real Unreal assets and in-editor validation; this repository does not pretend they already exist.

## Open on Windows
1. Install Unreal Engine 5.4 or newer from Epic Games Launcher.
2. Clone this repository and switch to branch `ue5-rebuild`.
3. Open `BlackVault.uproject`; let Unreal generate project files and compile the C++ module.
4. Press Play. Controls: WASD / arrows to move, mouse to look, Shift to sprint, E to interact with the sliding door.

## Performance reality
The previously reported laptop is a Ryzen 5 3500U with integrated Radeon Vega graphics, and the last reported free space on C: was about 1.09 GB. UE5 editor and high-end rendering may be impractical until storage is cleared and RAM is confirmed. Keep the project and derived-data cache on D: where possible, use low scalability initially, and do not expect GTA-level graphics to run smoothly on that hardware.

## Deployment
Railway hosts the legacy browser prototype on `main`. It does not run an Unreal Engine game build. The native project must be opened and compiled in Unreal on Windows.
