# Week 6 — OpenVINS library integration
## Module 11 — Dataset adapter

Implement a reusable standalone dataset reader.

![alt text](images/dataset_adapter.png)

---

## Module 12 — Understand the OpenVINS source code
Study the relevant classes in the actual repository.

| Component | Responsibility | Priority |
|---|---|---|
| `VioManager` | Estimator orchestration | Essential |
| `VioManagerOptions` | Configuration | Essential |
| `TrackKLT` | Feature tracking | High |
| `Propagator` | IMU prediction | Essential |
| `State` | Estimator state | Essential |
| `IMU` | IMU state and velocity | Essential |
| `UpdaterMSCKF` | Visual measurement correction | High |
| `StateHelper` | State and covariance operations | High |


OpenVINS provides separate entry points for IMU data, camera images and simulated feature measurements. OpenVINS

Your implementation exercises will focus on:

- Creating the estimator.
- Loading calibration.
- Feeding IMU measurements.
- Feeding camera measurements.
- Checking initialization.
- Reading velocity.
- Recording state timestamps.
- Exporting results.