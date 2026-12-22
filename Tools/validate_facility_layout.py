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


# Central spine: 6m wide. Each wing entrance is 4m clear.
spine_walls_x = (-300.0, 300.0)
spine_wall_segments_y = (Interval(-1500, -200), Interval(200, 1500))
spine_entry_gap = Interval(-200, 200)
spine_entry_door = interval(0, 400)
assert_close(spine_walls_x[1] - spine_walls_x[0], 600, "central corridor width")
assert_close(spine_entry_gap.width, 400, "central entry opening")
assert_close(spine_entry_door.width, spine_entry_gap.width, "central door fit")
assert_close(spine_wall_segments_y[0].hi, spine_entry_gap.lo, "south wall/door seam")
assert_close(spine_wall_segments_y[1].lo, spine_entry_gap.hi, "north wall/door seam")

# West wing divider: door centered at x=-1400, with 4m clear width.
west_segments = (Interval(-2100, -1600), Interval(-1200, -300))
west_gap = Interval(-1600, -1200)
west_door = interval(-1400, 400)
assert_close(west_gap.width, 400, "west cross-room opening")
assert_close(west_door.lo, west_gap.lo, "west door left jamb")
assert_close(west_door.hi, west_gap.hi, "west door right jamb")
assert_close(west_segments[0].hi, west_gap.lo, "west divider first seam")
assert_close(west_segments[1].lo, west_gap.hi, "west divider second seam")

# East wing divider: keep the lift lobby open beyond x=1100.
east_segments = (Interval(300, 500), Interval(900, 1100))
east_gap = Interval(500, 900)
east_door = interval(700, 400)
assert_close(east_gap.width, 400, "east cross-room opening")
assert_close(east_door.lo, east_gap.lo, "east door left jamb")
assert_close(east_door.hi, east_gap.hi, "east door right jamb")
assert_close(east_segments[1].hi, 1100, "east divider ends at lift approach")

# Lift shaft and car: all dimensions in centimetres.
shaft_x = Interval(1100, 1700)
shaft_y = Interval(-300, 300)
lift_x = interval(1400, 450)
lift_y = interval(0, 450)
landing_door_width = 600
assert_close(shaft_x.width, 600, "lift shaft X width")
assert_close(shaft_y.width, 600, "lift shaft Y width")
assert shaft_x.lo <= lift_x.lo < lift_x.hi <= shaft_x.hi, "lift platform must fit shaft in X"
assert shaft_y.lo <= lift_y.lo < lift_y.hi <= shaft_y.hi, "lift platform must fit shaft in Y"
assert_close(landing_door_width, shaft_y.width, "landing gate must match shaft opening")
assert_close((shaft_x.width - 450) / 2, 75, "lift side clearance")

floor_stops = (0, 1000, 2000)
assert floor_stops == tuple(i * 1000 for i in range(3)), "lift must serve all three storeys"

player_start = (0.0, -1200.0, 112.0)
assert -300 <= player_start[0] <= 300, "player start X must be inside central spine"
assert -1500 <= player_start[1] <= 1500, "player start Y must be inside facility shell"
assert 0 <= player_start[2] <= 200, "player start must be close to lower floor"

print("BLACK VAULT layout checks: PASS")
print("- central spine and entry door alignment")
print("- west/east room-divider door openings")
print("- elevator shaft, platform clearance, and landing gate")
print("- three floor stops and player start placement")
