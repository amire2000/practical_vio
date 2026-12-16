# Week 3 — Visual motion estimation

## Module 05 — Optical flow
Understand visually how translation creates image motion.

| Movement | Expected visual pattern |
|---|---|
| Forward motion with forward camera | Radial expansion |
| Horizontal motion with downward camera | Approximately parallel displacement over level ground |
| Camera rotation | Rotation-induced optical flow |
| Increasing scene distance | Smaller translation-induced displacement |
| Increasing velocity | Larger displacement for fixed depth and frame interval |


### Introduce monocular scale problem

For a simplified downward-looking camera over a flat surface:

$$
|V_x| \approx \frac{|\Delta u|Z}{f_x\Delta t}
$$

| Parameter | Value |
|---|---:|
| Depth | 5 m |
| Focal length | 500 px |
| Frame interval | 0.04 s |
| Pixel displacement | 8 px |


$$
|V_x|=\frac{8\cdot5}{500\cdot0.04}
=2\ m/s
$$

This exercise introduces the monocular scale problem. Without knowing depth, several combinations of speed and distance can produce the same optical flow.

---

## Module 06 — Feature tracking
Implement a simple visual frontend using OpenCV.

- Shi-Tomasi feature detection.
- Lucas-Kanade tracking.
- Pyramidal optical flow.
- Forward-backward verification.
- Feature lifetime.
- Feature distribution.
- Outlier rejection.