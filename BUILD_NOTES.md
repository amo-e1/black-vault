# BLACK VAULT - rebuild checkpoint

The C++ greybox defines three underground levels with a shared open elevator shaft, proximity-opening sliding door prototypes, a central circulation spine, west-side operations/missile-display rooms, a labelled monitor wall, and world-space operator consoles.

The consoles operate:
- Facility lighting (power on/off).
- Command-centre monitor-wall panels and labels.
- Security lockdown (doors lock and close).
- Decorative missile display visibility.
- Elevator call to the current floor; a cabin panel requests the next floor.

The missile objects are decorative display geometry only. Monitor labels identify intended camera feeds, but there is no live camera rendering yet. The door panels are still opaque temporary meshes, not finished glass. Engine BasicShapes are temporary; this is not yet a realistic art pass or a finished game.

## Required Unreal Editor validation

1. Generate project files using Unreal Engine 5.4.
2. Compile the BlackVaultEditor target.
3. Inspect the Output Log for missing module, component, or asset errors.
4. Press Play and verify movement, mouse look, and player spawn.
5. Approach the sliding doors and verify they open automatically; test security lockdown.
6. Aim at each control console and press E; verify its text and the related system state.
7. Test elevator calls from each floor and the in-car next-floor panel. Confirm the character rides the platform.
8. Replace greybox meshes with appropriately licensed production meshes and materials before calling the environment visually complete.
