# Week 2 coordinate frames lesson

**Created** 2026-12-16  
**Status** Implemented

Use a 90° turn to connect physical axes, matrix columns, and the
quaternion representation of the same body-to-world rotation.

- Use column vectors and destination-from-source subscripts throughout.
- Use ENU for the worked world frame, forward-left-up for the worked body
  frame, and right-down-forward for the camera optical frame. Treat IMU axes
  and OpenVINS global heading as properties of the actual setup.
- Use a scalar-last Hamilton quaternion in Python and identify the OpenVINS
  JPL convention at the integration boundary.
- Follow the synthetic turn with checked-in TUM VI calibration so learners
  can verify real mount directions without downloading a dataset.

The [lesson](../../docs/modules/week2/coordinate-frames.md) includes the
[Python demo](../../examples/week2/coordinate_frames/README.md) as a code snippet.
