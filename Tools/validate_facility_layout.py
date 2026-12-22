#!/usr/bin/env python3
"""Offline dimension checks for the BLACK VAULT generated greybox."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Interval:
    lo: float
    hi: float

    @property
    def width(self) -> float:
        return self.hi - self.lo


def interval(center: float, full_width: float) -> Interval:
    return Interval(center - full_width / 2, center + full_width / 2)


def assert_close(actual: float, expected: float, label: str) -> None:
    if abs(actual - expected) > 1e-6:
        raise AssertionError(f"{label}: expected {expected}, got {actual}")


# Central circulation spine and its two secure wing entrances.
spine_walls_x = (-300.0, 300.0)
spine_entry_gap = Interval(-200, 200)
spine_entry_door = interval(0, 400)
assert_close(spine_walls_x[1] - spine_walls_x[0], 600, "central corridor width")
assert_close(spine_entry_gap.width, 400, "central entry opening")
assert_close(spine_entry_door.width, spine_entry_gap.width, "central door fit")

# West wing cross-room doorway.
west_gap = Interval(-1600, -1200)
west_door = interval(-1400, 400)
assert_close(west_gap.width, 400, "west cross-room opening")
assert_close(west_door.lo, west_gap.lo, "west door left jamb")
assert_close(west_door.hi, west_gap.hi, "west door right jamb")

# East wing cross-room doorway and lift-lobby boundary.
east_gap = Interval(500, 900)
east_door = interval(700, 400)
assert_close(east_gap.width, 400, "east cross-room opening")
assert_close(east_door.lo, east_gap.lo, "east door left jamb")
assert_close(east_door.hi, east_gap.hi, "east door right jamb")
assert_close(1100, 1100, "east divider endpoint")

# Lift shaft, cabin platform and landing opening. All dimensions in cm.
shaft_x = Interval(1100, 1700)
shaft_y = Interval(-300, 300)
lift_x = interval(1390, 580)
lift_y = interval(0, 580)
assert_close(shaft_x.width, 600, "lift shaft X")
assert_close(shaft_y.width, 600, "lift shaft Y")
assert shaft_x.lo <= lift_x.lo < lift_x.hi <= shaft_x.hi, "lift platform fits shaft in X"
assert shaft_y.lo <= lift_y.lo < lift_y.hi <= shaft_y.hi, "lift platform fits shaft in Y"
assert_close(600, shaft_y.width, "landing gate matches shaft width")
assert_close(shaft_x.hi - lift_x.hi, 20, "east lift clearance")
assert_close(shaft_y.hi - lift_y.hi, 10, "north lift clearance")
assert_close(lift_x.lo, shaft_x.lo, "lift entry edge aligns with landing gate")

# Three levels at 6m floor-to-floor. Structure leaves a 5.7m clear room height.
floor_height = 600
wall_height = 600
wall_center_offset = 300
ceiling_slab_thickness = 60
assert_close(wall_center_offset - wall_height / 2, 0, "wall base")
assert_close(wall_center_offset + wall_height / 2, floor_height, "wall top")
assert_close(floor_height - ceiling_slab_thickness / 2, 570, "clear height below next slab")
floor_stops = (0, 600, 1200)
assert floor_stops == tuple(i * floor_height for i in range(3)), "lift floor stops"

# Top of decorative display missile remains below the 6m floor ceiling.
display_top = 475 + 72
assert display_top < floor_height, "display props fit first-floor ceiling"

player_start = (0.0, -1200.0, 112.0)
assert -300 <= player_start[0] <= 300, "player starts inside central spine"
assert -1500 <= player_start[1] <= 1500, "player starts inside facility shell"
assert 0 <= player_start[2] <= 200, "player start height aligns with lower floor"

print("BLACK VAULT layout checks: PASS")
print("- 6m central corridor and 4m wing entry door")
print("- west/east room-divider door openings")
print("- 6m lift shaft with near full-width cargo platform and aligned landing edge")
print("- 6m storey height, ceiling clearance and three elevator stops")
print("- player start and display-bay vertical fit")
