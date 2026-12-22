# BLACK VAULT - rebuild checkpoint

The C++ greybox now defines three underground levels with a shared open elevator shaft, sliding security doors, a central circulation spine, west-side operations/missile-display rooms, a monitor wall, and world-space control consoles.

The consoles operate:
- Facility lighting (power on/off).
- Command-centre monitor-wall visibility.
- Security lockdown (doors lock and close).
- Decorative missile display bay visibility.
- Elevator travel cycling between all three levels.

The missile objects are decorative display geometry only. The monitor wall is currently placeholder geometry, not live camera feeds. Engine BasicShapes are temporary; this is not yet a realistic art pass or a finished game.

## Required Unreal Editor validation

1. Generate project files using Unreal Engine 5.4.
2. Compile the BlackVaultEditor target.
3. Inspect the Output Log for missing module, component, or asset errors.
4. Press Play and verify movement, mouse look, and player spawn.
5. Aim at each console and press E; verify its text and the related system state.
6. Test each sliding door normally and during security lockdown.
7. Test elevator access on all three floors, including character support while moving.
8. Replace greybox meshes with appropriately licensed production meshes and materials before calling the environment visually complete.
