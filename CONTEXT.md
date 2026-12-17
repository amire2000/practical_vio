# practical_vio

- **VIO estimate** — Velocity of the IMU origin in m/s, expressed in the
  OpenVINS local global frame before evaluation alignment.
- **Camera mount** — Front-left RGB or downward RGB, each with its own
  calibration. Each run uses one camera and the same measured six-axis IMU
  stream from the selected flight.
- **Replay** — Recorded sensor input fed to a fresh standalone OpenVINS
  instance in acquisition-time order. Reference data stays outside replay.
- **Development flight** — The Mid-Air trajectory used to develop the pipeline,
  select the baseline and debug the evaluator.
- **Held-out flight** — A separate same-weather trajectory reserved until the
  baseline and scoring rules are frozen.
- **Availability** — The fraction of scheduled image epochs with valid estimates,
  including startup in the denominator. Paired accuracy uses common valid
  image epochs and aligns reference to state time.
- **Frame transform** — `R_A←B` expresses a vector from frame B in frame A.
  The corresponding rigid transform also adds the position of B's origin
  expressed in A when transforming a point.
