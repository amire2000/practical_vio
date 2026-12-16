# Week 5 — Kalman filter and MSCKF

## Module 09 — Kalman filter intuition
This module connects directly to your existing Kalman filter studies.

Understand the following variables:

| Variable | Meaning |
|---|---|
| \(x\) | Estimated state |
| \(P\) | State uncertainty |
| \(Q\) | Process noise |
| \(R\) | Measurement noise |
| \(K\) | Kalman gain |
| \(H\) | Measurement Jacobian |


Start with a one-dimensional velocity estimator, then introduce velocity and position together.

---

## Module 10 — Understanding MSCKF

MSCKF means Multi-State Constraint Kalman Filter.

This is the most mathematically demanding module of the course.

![alt text](images/msckf.png)

Learn progressively:

1. Camera pose cloning.
2. Feature tracks.
3. Triangulation.
4. Reprojection error.
5. Jacobian intuition.
6. Nullspace projection.
7. Measurement gating.
8. State correction.
9. Marginalization.

You do not need to derive the entire MSCKF algorithm before using OpenVINS. The checkpoint is understanding how a pixel measurement can correct the velocity state through correlations in the filter.