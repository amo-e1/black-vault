# BLACK VAULT - rebuild checkpoint

The C++ greybox defines three underground levels, a shared elevator shaft, a three-sided elevator cabin with a moving roof and walls, landing safety gates, automatic sliding-door prototypes, a central circulation spine, west-side operations and missile-display rooms, labelled command monitors, and operator consoles.

Interactive systems currently represented in code:
- Facility lighting: power on/off.
- Command-centre monitor panels and labels: show/hide.
- Security lockdown: lock/unlock sliding doors and elevator gates.
- Decorative missile display visibility: show/hide.
- Elevator: each landing console requests its own floor; the cabin panel requests the next floor.
- Lift landing safety: each gate remains safety-locked unless the lift is stopped at that level.

## Still placeholder / not finished

- All architecture, cabin panels, screens, and missile display meshes are temporary BasicShapes.
- Door/cabin panels are opaque placeholder meshes, not real glass/metal materials.
- Monitor labels are signage only; no live security camera rendering exists.
- Missile objects are decorative props only and cannot launch.
- The concealed desert mountain entrance, final room layouts/furnishings, drivable vehicle, animation, ambience, and polished art pass are not implemented.
- The Unreal project has not been compiled or tested in Unreal Editor from this environment.

## Required editor validation

1. Generate project files using Unreal Engine 5.4 and compile the BlackVaultEditor target.
2. Check the Output Log for missing module, component, or asset errors.
3. Press Play; verify movement, mouse look, and player spawn.
4. Approach doors and verify proximity opening; test the lockdown override.
5. Request the lift at each landing. Confirm only the current floor gate opens.
6. Ride to the other levels and use the in-cabin next-floor panel; verify the character moves with the platform and the cabin clears each landing.
7. Replace all temporary meshes/materials with licensed production assets before calling the facility visually complete.
