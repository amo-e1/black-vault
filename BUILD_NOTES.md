# BLACK VAULT - rebuild checkpoint

The C++ blockout now defines a three-level underground plan with a 6m-wide central spine, separate north/south rooms on both wings, cross-wing security doors, a shared elevator shaft, and a three-sided lift cabin with moving walls/roof and cabin lighting.

Room zoning:
- Level 0: west/south missile-display bay and east/south logistics/maintenance bay.
- Level 1: west/north command room with four labelled surveillance screens and four control consoles.
- Level 2: east/north research room and east/south crew-support room.
- All levels: central access spine, west/east secure doors, and elevator lobby with floor-specific call station.

Interactive systems represented in code:
- Facility lighting: power on/off.
- Command-centre monitor panels and labels: show/hide.
- Security lockdown: lock/unlock access doors and elevator landing gates.
- Decorative missile display: show/hide.
- Elevator: landing consoles request their own floor; cabin button requests the next floor.
- Lift landing safety: each gate remains locked unless the lift is stopped at that level.

## Still placeholder / not finished

All room architecture, equipment, cabin panels, screens, and missile-display meshes use Unreal Engine BasicShapes. Door/cabin panels are opaque placeholders. Monitor labels are signage only; no live camera rendering exists. Missile objects are decorative props only and cannot launch. The concealed mountain entrance, detailed final furnishing, drivable vehicle, animation, ambience, realistic material pass, and final art are not implemented.

The current source changes are committed to GitHub, but have not been compiled or played in Unreal Editor from this environment.

## Required editor validation

1. Generate project files using Unreal Engine 5.4 and compile the BlackVaultEditor target.
2. Inspect the Output Log for missing module, component, or asset errors.
3. Press Play; verify movement, mouse look, and player spawn.
4. Check that the main corridor and all four room entrances have clear openings.
5. Approach doors and verify proximity opening; test the global lockdown override.
6. Use the lift from each floor. Confirm only the current floor gate opens.
7. Ride to levels 1 and 2; verify the player follows the platform and cabin clears each landing.
8. Visit the command room, toggle each console, and verify the displayed state.
9. Replace greybox meshes with appropriately licensed production assets before calling the facility visually complete.
