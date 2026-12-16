---
tags:
  - course
  - visual-inertial odometry
  - OpenVINS
---

# practical vio

Learn to estimate drone velocity with **one camera and one six-axis IMU** using
OpenVINS. Replay the same simulated flight twice with Mid-Air recordings to
find when a **front-left** or **downward** camera gives a more reliable estimate
of horizontal and vertical velocity.

- 8 weeks
- 16 learning sessions
- 48 practical exercises
- Diagrams and worked mathematical examples
- Python experiments and C++ integration
- Dataset-based evaluation
- Optional Radxa deployment


## Course objective

![alt text](images/hello_wins.png)

Your primary output will be:

$$
\mathbf{v} =
\begin{bmatrix}
v_x\\
v_y\\
v_z
\end{bmatrix}
\quad [m/s]
$$

You should also understand:

- How OpenVINS recovers metric velocity.
- How camera orientation affects estimation.
- How the IMU and camera correct each other's weaknesses.
- How calibration affects accuracy.
- How to detect unreliable estimates.
- How to measure computational latency and accuracy independently.
  

---

- [Roadmap](roadmap.md) — see the milestones, comparison rules and capstone.
- [Syllabus](syllabus.md) — plan 16 sessions with three exercises each.

All sessions are currently planned.
