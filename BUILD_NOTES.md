# BLACK VAULT - rebuild checkpoint

The C++ greybox defines three underground levels with 6m floor-to-floor spacing and approximately 5.7m clear height below the next slab. The plan has a 6m-wide central spine, separate north/south secure rooms on both wings, an elevator shaft and enclosed three-sided cabin, automatic sliding doors, room blockout props, a Level 1 command room, a Level 0 missile display bay, and Level 2 research/crew-support spaces.

Interactive systems represented in code:
- Facility lighting and elevator-cabin light: power on/off.
- Door proximity sensors: disabled when facility power is off; manual E interaction remains as a backup.
- Command-centre monitor panels and labels: show/hide.
- Security lockdown: lock/unlock access doors and elevator landing gates.
- Decorative missile display: show/hide.
- Elevator: landing consoles request their own floor; cabin button requests the next floor.
- Lift landing safety: each gate remains safety-locked unless the lift is stopped at that level.

## Offline checks

Run \`python Tools/validate_facility_layout.py\` to verify corridor/door alignment, lift shaft/platform clearances, three storey heights, ceiling clearance and display-bay vertical fit. This validates dimension arithmetic only; it does not validate Unreal collision or gameplay.

## Still placeholder / not finished

All room architecture, equipment, cabin panels, screens and missile-display meshes use Unreal Engine BasicShapes. Door/cabin panels are opaque placeholders. Monitor labels are signage only; there is no live camera rendering. Missile objects are decorative props only and cannot launch. The concealed mountain entrance, detailed final furnishing, drivable vehicle, animation, ambience, realistic material pass and final art are not implemented.

The current C++ source has not been compiled or played in Unreal Editor from this environment. Once Unreal Engine 5.4 and Visual Studio C++ tools are installed on Windows, run \`Tools/build_ue54.ps1\` (or pass \`-EngineRoot\`) to compile the editor target.
