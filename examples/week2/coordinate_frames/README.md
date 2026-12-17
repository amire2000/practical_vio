# Coordinate frames demo

From the repository root, use the course virtual environment.

```bash
uv sync
.venv/bin/python examples/week2/coordinate_frames/coordinate_frames.py
```

The script checks the rotation and quaternion on basis vectors and saves
`outputs/week2/coordinate-frames.png`. At 90° the nose-following velocity
is `(0, 3, 0)` m/s in world coordinates and the fixed eastward velocity
is `(0, -3, 0)` m/s in body coordinates.

The demo uses synthetic yaw about the vertical axis with co-oriented body
and world axes at zero yaw. The lesson's separate TUM VI exercise uses the
checked-in calibration and requires no dataset download.
