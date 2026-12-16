# Week 2 — Coordinate systems and camera geometry
## Module 03 — Coordinate frames

![alt text](images/coordinate_frame.png)

Learn:

- World frame.
- Body frame.
- Camera frame.
- NED and ENU conventions.
- Rotation matrices.
- Quaternions.
- Intrinsic and extrinsic calibration.


$$
\mathbf{v}_{world}
=
R_{world\leftarrow body}
\mathbf{v}_{body}
$$

Example exercise:

A vehicle moves forward at 3 m/s and changes its heading by 90 degrees. Plot the velocity vector in both world and body coordinates.

---

## Model 04 - Camera projection

Learn how a 3D point becomes a 2D pixel.

$$
u=f_x\frac{X}{Z}+c_x
$$

$$
v=f_y\frac{Y}{Z}+c_y
$$

| Variable | Meaning |
|---|---|
| \(X,Y,Z\) | Point in camera coordinates |
| \(f_x,f_y\) | Focal length in pixels |
| \(c_x,c_y\) | Principal point |
| \(u,v\) | Image coordinates |


Exercises

- Project synthetic 3D points into an image.
- Change camera distance.
- Change focal length.
- Rotate the camera by 90 degrees.
- Visualize the same scene from both mounts.
- Introduce incorrect camera calibration and observe the resulting projection error.