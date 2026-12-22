# BLACK VAULT - rebuild checkpoint

The UE5 C++ blockout now defines three underground levels, a central circulation spine, secure wings, a lift shaft kept open through the floor slabs, sliding doors, and world-space operator consoles.

The consoles are intended to operate:
- Facility lighting (power on/off).
- Command-centre monitor wall visibility.
- Security lockdown (doors lock and close).
- Decorative missile display bay visibility.
- Elevator call between the lower and middle levels.

The missile objects are decorative display geometry only. The monitor wall is currently a set of placeholder panels, not live camera feeds. Engine BasicShapes are still being used, so this is not yet a realistic art pass or a finished game.

## Required Unreal Editor validation

1. Generate project files using Unreal Engine 5.4.
2. Compile the BlackVaultEditor target.
3. Open the project and inspect the Output Log for missing module, component, or asset errors.
4. Press Play and verify movement, mouse look, and the new start position.
5. Aim at each console and press E; verify its on-screen text and the related system state.
6. Test each sliding door normally and during security lockdown.
7. Ride the elevator between the lower and middle levels and verify character support while the platform moves.
8. Replace all greybox geometry with appropriately licensed production meshes and materials before calling the environment visually complete.
