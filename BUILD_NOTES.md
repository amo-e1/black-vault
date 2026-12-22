# BLACK VAULT - rebuild checkpoint

The C++ greybox defines three underground levels, a shared elevator shaft, automatic sliding-door prototypes, a central circulation spine, west-side operations and missile-display rooms, labelled command monitors, and operator consoles.

Interactive systems currently represented in code:
- Facility lighting: power on/off.
- Command-centre monitor panels and labels: show/hide.
- Security lockdown: lock/unlock sliding doors.
- Missile display: show/hide decorative models.
- Elevator: each landing console requests its own floor; the in-car panel requests the next floor.
- Elevator landing safety: each landing gate remains safety-locked unless the lift is stopped at that floor.

The missile objects are decorative display geometry only. Monitor labels identify intended camera feeds, but there is no live camera rendering. Door panels are opaque placeholder meshes, not finished glass. Engine BasicShapes are temporary; this is not yet a realistic art pass or a finished game.

## Required Unreal Editor validation

1. Generate project files using Unreal Engine 5.4.
2. Compile the BlackVaultEditor target.
3. Inspect the Output Log for missing module, component, or asset errors.
4. Press Play and verify movement, mouse look, and player spawn.
5. Approach the doors and verify proximity opening; test the security lockdown override.
6. Request the elevator at each landing; verify doors stay locked when the lift is absent.
7. Ride the elevator and use the in-car next-floor panel; verify player movement-base behaviour.
8. Replace greybox meshes with appropriately licensed production meshes and materials before calling the environment visually complete.
