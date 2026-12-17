---
tags:
  - course
  - syllabus
---

# Syllabus

| Week | Module | Main subject | Practical exercise | Math level |
|---|---|---|---|---|
| 1 | 01 | Introduction to VIO and OpenVINS | Run OpenVINS simulation | 🟢 Basic |
| 1 | 02 | Mid-Air dataset | Build synchronized dataset viewer | 🟢 Basic |
| 2 | 03 | Coordinate systems | Transform vectors between frames | 🟡 Medium |
| 2 | 04 | Camera geometry | Implement camera projection | 🟢 Basic |
| 3 | 05 | Optical flow and motion | Visualize translation and rotation | 🟡 Medium |
| 3 | 06 | Feature tracking | Implement KLT tracking | 🟢 Basic |
| 4 | 07 | IMU propagation | Integrate acceleration into velocity | 🟡 Medium |
| 4 | 08 | Scale and initialization | Investigate drift and startup | 🟡 Medium |
| 5 | 09 | Kalman filter fundamentals | Implement a small estimator | 🟡 Medium |
| 5 | 10 | MSCKF algorithm | Visualize feature constraints | 🔴 Advanced |
| 6 | 11 | Dataset integration | Implement Mid-Air adapter | 🟢 Basic |
| 6 | 12 | OpenVINS C++ integration | Extract estimated velocity | 🟡 Medium |
| 7 | 13 | Accuracy evaluation | Compare estimated and reference velocity | 🟡 Medium |
| 7 | 14 | Failure analysis | Introduce controlled errors | 🟡 Medium |
| 8 | 15 | Camera comparison | Compare forward and downward mounts | 🟡 Medium |
| 8 | 16 | Embedded performance | Benchmark PC and Radxa | 🟢 Basic |

## Week 1

**See the output first.** Practice reading velocity units and sensor timing.

### 1. Run OpenVINS

1. Follow the [OpenVINS setup guide](week1/openvins-setup.md) to compile the pinned
   OpenVINS revision in Release mode with `ENABLE_ROS=OFF`. Record dependencies,
   compiler, revision and build commands.
2. Run `run_simulation`. Find where simulated features enter the estimator.
   Repeat with one camera and stereo disabled, and verify the effective settings.
3. Plot state time and the three velocity components with units, frame and first
   valid estimate. Overlay available simulator truth and check how the simulator
   initializes the state.

### 2. Inspect Mid-Air

Follow the [Mid-Air setup guide](week1/midair-setup.md) before inspecting the flight.

1. Inspect the trajectory's HDF5 groups, shapes, types and attributes. Decode the
   two camera image lists, resolve paths and flag missing files.
2. Build a synchronized front-left and downward image viewer with gyro and
   accelerometer plots. Scrub through a turn.
3. Draw a timeline for the first 80 ms. Verify the common epoch and zero-based
   indexing. At the nominal 25 Hz camera and 100 Hz IMU rates, image 10 and IMU
   sample 40 should meet at 0.4 s.

## Week 2

**Work out where the camera points.** Use rotations and perspective division
to verify both mounts.

### 3. [Separate coordinate frames](modules/week2/coordinate-frames.md)

1. Draw the positive axes of each camera on its image using the sensor figure.
   Mark both the optical axis and the direction of image right.
2. Construct each rotation from basis vectors. Check orthogonality, determinant,
   round-trip transforms and physical axis directions. Check the direction the
   pinned OpenVINS loader expects for stored extrinsics.
3. Convert a sample NED velocity to ENU and identify the remaining heading
   offset. Express a fixed world velocity in body axes during a 90° yaw.

### 4. Predict a pixel

1. Project a center point and an off-axis point for a 1024 × 1024 image. Sketch
   the rays and image plane.
2. Double the depth, then halve the image dimensions. Compare overlays with
   scaled and unscaled intrinsics.
3. Draft both mount configurations with intrinsics from decoded dimensions.
   Verify translation, optical axis and one off-axis direction. Record distortion
   assumptions and keep calibration fixed for the baseline.

## Week 3

**Connect image motion to motion through the scene.** Study depth, scale and
tracking residuals.

### 5. Predict optical flow

1. Plot flow fields for forward and sideways motion at depths of 2, 5 and 10 m,
   with image y increasing downward and a shared arrow scale.
2. Predict the pixel shift for a sideways move using speed, depth, focal length
   and frame interval. Double the depth, then recover speed from a measured shift
   at known depth.
3. Verify that doubling speed and depth leaves the same translational flow.
   Compare both Mid-Air views at matched times and mark effects of rotation,
   terrain slope and varying depth.

### 6. Follow a corner over time

1. Pick five static corners in each view. Predict and draw their displacements
   across adjacent frames.
2. Track OpenCV corners with pyramidal Lucas–Kanade. Check tracking status,
   plot forward–backward residuals and compare two rejection thresholds.
3. Overlay track age on matching clips and compare median lifetime, occupancy of
   a 4 × 4 image grid and fraction lost during a turn. Inspect the worst frame.
   Use the Python tracker for diagnosis and OpenVINS's own tracker for replay.

## Week 4

**Study inertial prediction and initialization.** Connect integration, gravity and
bias to drift and startup.

### 7. Predict velocity from specific force

1. Generate a ten-second rest example in a z-up frame and verify that rotating
   specific force and adding gravity gives near-zero velocity.
2. Introduce a horizontal accelerometer bias, then run a separate example with
   a 1° tilt error. Compare the resulting velocity drift.
3. Integrate a short measured IMU segment twice, using verified reference
   attitude for one diagnostic and gyro-integrated attitude for the other.
   Compare both velocity changes with reference.

### 8. Initialize scale, gravity and bias

1. Plot position and velocity for rest, uniform motion and acceleration from
   rest. Identify which motion supplies a useful startup cue.
2. Identify candidate startup windows from gyro magnitude, accelerometer
   variation and image displacement. Compare them with reference motion afterward.
3. Inspect initialization settings in the pinned revision. Predict behavior for
   static and moving starts, set the maximum wait and define failure before
   testing those predictions in Session 12.

## Week 5

**Trace a visual correction to velocity.** Use variance, cross-covariance and
nullspace projection.

### 9. Work a Kalman correction

1. Calculate a scalar gain, corrected velocity and posterior variance for a
   2 m/s prediction and 1 m/s observation with variances of 0.25 and
   0.75 (m/s)², respectively.
2. Plot the prior, measurement likelihood and posterior. Vary measurement
   variance and explain how the correction changes.
3. Use a position observation to update velocity through cross-covariance.
   Repeat with zero cross-covariance.

### 10. Read the MSCKF

1. Sketch three camera poses viewing one feature, compare wide and narrow
   baselines, and calculate a sample pixel residual.
2. Use full SVD on a full-rank 6 × 3 feature Jacobian. Check that projection
   onto the left nullspace removes the feature perturbation and leaves three
   constraints.
3. Trace propagation, cloning, gating, correction and stale clone removal
   through `VioManager`, `TrackKLT` when configured, `Propagator`,
   `UpdaterMSCKF` and `StateHelper`. Identify optional persistent SLAM features.

## Week 6

**Build the standalone replay.** Work with acquisition timestamps,
interpolation and state snapshots.

### 11. Write the Mid-Air adapter

1. Export `imu.csv`, `front.csv` and `down.csv` with acquisition times in
   seconds, preserving source indices and raw readings. Use rad/s and m/s²
   for the estimator IMU stream and store reference velocity separately.
2. Check finite values, stream endpoints, timestamp order, image decoding
   and identical IMU checksums. Inject a duplicate timestamp and missing image
   to verify diagnostics.
3. Merge by acquisition time and buffer IMU samples that bracket image time.
   Test an image at 45 ms with samples at 40 and 50 ms. Feed each IMU sample
   once, flag unsupported endpoints and check the configured noise units.

### 12. Connect the estimator

1. Create a fresh `VioManager` per mount and check the pinned API. Feed
   measured IMU samples and grayscale images with a valid mask and camera ID.
2. After initialization, log advancing IMU velocity snapshots with run ID,
   mount, state time, image time, frame, three velocity components and
   processing duration. Log startup attempts, gaps and stale states separately.
3. Replay both mounts on the development flight, test the startup windows
   from Session 8 and compare repeated runs for consistency. Plot velocity,
   track counts and initialization events.

## Week 7

**Verify the score and explain failures.** Use vector error, RMSE and
percentiles on comparable samples.

### 13. Align and score

1. Verify frame conventions and fit a constant yaw per run using a predeclared
   moving interval. Detect weak alignment and exclude the interval from scoring.
2. Interpolate reference to valid state times, pair common valid image epochs
   and measure full-recording coverage. Compute the error metrics in the
   [capstone roadmap](roadmap.md).
3. Test perfect estimates, missing rows, a 90° yaw offset, inverted vertical
   sign and doubled scale. Plot component traces, horizontal speed and
   vector error on one time axis.

### 14. Diagnose the worst second

1. Find the worst one-second interval by horizontal RMSE on shared valid samples.
   Compare both views, feature tracks, gyro norm and error traces. Inspect
   outages separately.
2. Test one change at a time for both views. Try a +10 ms camera timestamp
   offset, half the feature budget and 50 Hz IMU input. Document subsampling,
   filtering and noise assumptions.
3. Predict each effect, compare coverage, startup, error and processing cost,
   then restore baseline to check whether the effect disappears.

## Week 8

**Make a defensible recommendation.** Combine held-out evidence, coverage,
latency and throughput.

### 15. Evaluate an unseen flight

1. Freeze the estimator revision, configuration, feature budget, initialization,
   alignment, scoring and failure rules before opening the reserved flight.
2. Run both mounts on the entire held-out trajectory and retain failed starts.
   Report scores separately for the development and held-out flights.
3. Compare turns, straight travel and weak-texture intervals using shared
   boundaries. State when you would choose each mount and what evidence would
   change your recommendation.

### 16. Measure runtime and plan a real test

1. Benchmark offline throughput and acquisition-paced replay on the PC.
   Measure processing time, output age, drops and queue length against the
   40 ms nominal frame interval.
2. If a Radxa board is available, repeat the replay and plot queue length.
   Map state time to the monotonic replay clock before measuring output age.
3. Plan a handheld test with a calibrated rigid mount, verified timing,
   exposure and noise, and recorded rest, rotation and straight segments.
   Use an independent synchronized motion reference to assess velocity error.

*Based on OpenVINS Codex Handoff, pp. 1–12.*
# Syllabus
