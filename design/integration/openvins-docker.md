# OpenVINS Docker build

**Created** 2026-12-15  
**Revised** 2026-12-16  
**Status** Docker build and simulator velocity comparison verified on Linux amd64.

Use a course-owned Ubuntu 24.04 image to give learners the same standalone
OpenVINS build for the Week 1 simulator and a possible later C++ replay.

## Decisions

- Pin the Linux amd64 base image by digest and OpenVINS by full commit.
  Build `ov_msckf` in Release mode with `ENABLE_ROS=OFF` and install its
  simulator, library, and headers. Ubuntu supplies the compiler and libraries.
- Derive a monocular smoke-test configuration from the pinned upstream
  simulator configuration. Use the included trajectory and save the estimator
  timing CSV in a writable host output directory. The simulator initializes
  from ground truth and consumes simulated feature measurements.
- Keep a single Mid-Air copy on the host. Containers can read it through a
  read-only bind mount. Run as the host UID and GID so outputs can be read and
  edited by the learner.
- Patch the pinned headless simulator to accept an optional velocity CSV path.
  After each advancing camera update, compare the estimated IMU velocity with
  the simulated velocity at the same instant. Convert camera time to IMU time
  with the simulator's true offset. Both velocities use the global frame.
- Plot the velocity components on the host so the guide shows both the
  estimator's motion estimate and the reference from a reproducible run.

```mermaid
flowchart LR
    A[Pinned OpenVINS source] --> B[Docker build and install]
    B --> C[Headless simulator]
    C --> D[Timing CSV on the host]
    C --> G[Paired velocity CSV on the host]
    G --> H[Velocity comparison plot]
    E[Mid-Air on the host] -->|Read-only mount| F[Future C++ replay]
    B -.-> F
```

See the [Week 1 syllabus](../../docs/syllabus.md#week-1) and the
[Docker build example](../../examples/openvins/docker-build/README.md).
