# Module 03 — Coordinate frames

By the end, you will be able to

- Identify **[world, body, IMU, and camera frames](#frames)** and sketch each camera's positive axes.
- Convert between **[NED and ENU](#ned-and-enu)** and recognize a separate heading offset.
- Build and reverse a **[rotation matrix](#rotation-matrices)** and use it to express drone velocity in another frame.
- Use a **[unit quaternion](#quaternions)** to apply an orientation and recognize the OpenVINS convention at the interface.
- Distinguish **[intrinsics and extrinsics](#camera-calibration)** and verify a camera mount using real calibration.

[Prerequisite · Week 1 datasets and setup](../../week1/index.md) ·
[Next · Camera projection](../../week2/index.md#module-04-camera-projection)

---

## Frames

A coordinate frame gives you an origin and three positive axes. Think of
standing beside a drone moving north with its nose pointed north. You and the
drone agree on its speed, but you might call its velocity *northward* while the
drone calls it *forward*. A rotation translates between those descriptions.

| Frame | Origin and axes |
| --- | --- |
| World $W$ | A fixed reference origin with axes defined by the application. This lesson uses east, north, up. |
| Body $B$ | A chosen origin on the drone. This lesson uses forward, left, up. |
| IMU $I$ | The IMU origin and its sensing axes. Use the sensor's axis definition and mounting transform if the body axes differ. |
| Camera $C$ | The optical center. Positive $x$ points image-right, positive $y$ points image-down, and positive $z$ points into the scene. |

![Top-down view of the body forward and left axes turning 90 degrees from east and north while the world axes stay fixed.](images/yaw.svg)

![Optical x points right and y points down in both images. Optical z points toward the nose in the forward mount and toward the ground in the downward mount.](images/camera.svg)

The camera diagram assumes ideal forward and downward mounts. The camera's
roll about its optical axis determines where image-right points on the airframe.
Use the mount calibration to find that direction.

---

## NED and ENU

Both conventions describe the same physical motion. East and north swap
component slots, and the vertical component changes sign.

| Convention | $+x$ | $+y$ | $+z$ |
| --- | --- | --- | --- |
| ENU | East | North | Up |
| NED | North | East | Down |

$$
R_{\mathrm{ENU}\leftarrow\mathrm{NED}}=
\begin{bmatrix}0&1&0\\1&0&0\\0&0&-1\end{bmatrix},
\qquad
\begin{bmatrix}2\\5\\-1\end{bmatrix}_{\mathrm{NED}}
\longmapsto
\begin{bmatrix}5\\2\\1\end{bmatrix}_{\mathrm{ENU}}\ \mathrm{m/s}.
$$

This conversion assumes both frames already agree on geographic north.
An OpenVINS local global frame can have a different initial heading.
Velocity comparison then needs a separate horizontal alignment.

---

## Rotation matrices

Read $R_{A\leftarrow B}$ as “from $B$ into $A$.” We write vectors as
columns. Each matrix column is one positive axis of $B$, expressed in $A$.
Multiplying by a vector adds those three columns weighted by the vector's
components.

At zero yaw the body axes align with ENU. After a $+90^\circ$ right-hand
rotation about up, body forward points north, body left points west, and body
up stays up. Put those three axes into columns.

$$
R_{W\leftarrow B}=
\begin{bmatrix}
0 & -1 & 0\\
1 & 0 & 0\\
0 & 0 & 1
\end{bmatrix},
\qquad
\mathbf v_W=R_{W\leftarrow B}\mathbf v_B
=\begin{bmatrix}0\\3\\0\end{bmatrix}\ \mathrm{m/s}
\quad\text{for}\quad
\mathbf v_B=\begin{bmatrix}3\\0\\0\end{bmatrix}\ \mathrm{m/s}.
$$

A proper rotation has perpendicular unit columns and determinant $+1$.
The transpose reverses the direction, so $R_{B\leftarrow W}=R_{W\leftarrow B}^\top$.
For a fixed eastward world velocity $\mathbf v_W=(3,0,0)^\top$, that same
transpose gives $\mathbf v_B=(0,-3,0)^\top$, which means motion to the
drone's right.

For a chain, apply the rightmost rotation first. The intermediate frame matches
on both sides of the multiplication.

$$
R_{C\leftarrow W}=R_{C\leftarrow I}R_{I\leftarrow W}.
$$

<div class="quiz" data-answer="b" data-explanation="Viewed from above, a 90° counterclockwise turn takes the nose from east to north. The first column of the body-to-world rotation matrix gives this new forward direction.">
<p><strong>Checkpoint</strong> The drone starts with its nose pointing east. Viewed from above, it yaws 90° counterclockwise. In the fixed world frame, which direction does the drone’s forward axis point now?</p>
<label><input type="radio" name="frames-matrix" value="a"> West</label><br>
<label><input type="radio" name="frames-matrix" value="b"> North</label><br>
<label><input type="radio" name="frames-matrix" value="c"> East</label><br>
<button class="quiz-check" type="button">Check answer</button>
<div class="quiz-result" aria-live="polite"></div>
</div>

---

## Quaternions

A quaternion is a compact way to carry a 3D orientation in estimator state or
logs. It uses four components and a unit-length constraint. A rotation matrix
is useful for applying that orientation to vectors and inspecting the mapped
axes. Quaternions also let you compose rotations without converting through
yaw, pitch, and roll, whose angle representation becomes singular at some
orientations.

Here we use **Hamilton, scalar last** $(x,y,z,w)$. For a unit rotation axis
$\hat{\mathbf a}$ and a right-hand angle $\theta$, the first three entries
are $\hat{\mathbf a}\sin(\theta/2)$, and the last is $\cos(\theta/2)$.
The identity is $(0,0,0,1)$. For our body-to-world quarter turn about $+z$,
$q=(0,0,\sqrt{2}/2,\sqrt{2}/2)$. Both $q$ and $-q$ rotate body forward
to world north. When comparing logged orientations, compare their action on
axes or account for the equivalent signs.

When reading a log or connecting two libraries, check the component order,
Hamilton versus JPL convention, and the source and destination frames. Then
try one basis vector with a known expected result. A zero quaternion cannot
represent an orientation. The Python example constructs a unit quaternion
from the angle and uses its vector part and two cross products to rotate.

<div class="quiz" data-answer="c" data-explanation="Negating all four components leaves the represented rotation unchanged.">
<p><strong>Checkpoint</strong> A log switches from a unit quaternion q to −q. What does that sign change tell you about the orientation?</p>
<label><input type="radio" name="frames-quaternion" value="a"> The vehicle turned 180°.</label><br>
<label><input type="radio" name="frames-quaternion" value="b"> The rotation now maps in the opposite direction.</label><br>
<label><input type="radio" name="frames-quaternion" value="c"> The represented orientation is the same.</label><br>
<button class="quiz-check" type="button">Check answer</button>
<div class="quiz-result" aria-live="polite"></div>
</div>

---

## Camera calibration

**Intrinsics** describe how camera coordinates turn into pixels. They include
focal lengths, the principal point, and a distortion model and coefficients.
**Extrinsics** describe the camera's orientation and offset relative to
another frame, such as the IMU.

For a point, rotate its coordinates and add the position of the IMU origin
expressed in camera axes, $\mathbf t_{C\leftarrow I}$. Stacking the two
operations in a single matrix gives a rigid transform.

$$
\mathbf p_C = R_{C\leftarrow I}\mathbf p_I + \mathbf t_{C\leftarrow I},
\qquad
T_{C\leftarrow I}=
\begin{bmatrix}R_{C\leftarrow I}&\mathbf t_{C\leftarrow I}\\\mathbf{0}^{\top}&1\end{bmatrix}.
$$

To reverse the transform, subtract the offset then apply the transpose. The
reverse translation is $-R_{C\leftarrow I}^\top\mathbf t_{C\leftarrow I}$.
For a velocity vector of a given point, changing its coordinate axes uses
rotation alone. Comparing the velocity of the camera center with the velocity
of the IMU origin is a different operation, because the two points can move
differently when the rig rotates.

<div class="quiz" data-answer="a" data-explanation="A point at the IMU origin has zero IMU coordinates, so its camera coordinates are exactly the extrinsic translation.">
<p><strong>Checkpoint</strong> What are the camera-frame coordinates of the IMU origin?</p>
<label><input type="radio" name="frames-calibration" value="a"> The translation in the IMU-to-camera transform</label><br>
<label><input type="radio" name="frames-calibration" value="b"> The third column of the rotation matrix</label><br>
<label><input type="radio" name="frames-calibration" value="c"> The camera's principal point</label><br>
<button class="quiz-check" type="button">Check answer</button>
<div class="quiz-result" aria-live="polite"></div>
</div>

---

## Run the Python experiment

From the repository root, use the course virtual environment.

```bash
uv sync
.venv/bin/python examples/week2/coordinate_frames/coordinate_frames.py
```

Open `outputs/week2/coordinate-frames.png`. The top row shows a velocity
that follows the nose. The bottom row shows a velocity that remains eastward
while the body turns. In NumPy, **`@`** is the matrix multiplication operator.
For example, `quarter_turn @ forward_body` returns world components.

```python
--8<-- "examples/week2/coordinate_frames/coordinate_frames.py"
```

---

## Dataset exercise · TUM VI camera mount

Open `examples/week1/tmu/tum_vi/kalibr_imucam_chain.yaml` from the repository
root. Under `cam0`, take the top-left $3\times3$ block of `T_cam_imu` as
$R_{C\leftarrow I}$. Take its top three entries in the last column as
$\mathbf t_{C\leftarrow I}$ in meters.

1. Use the matrix to find the positive camera optical axis and image-right axis
   in IMU coordinates. Which IMU axis is each closest to?
2. Check $R^\top R\approx I$, $\det R\approx 1$, and round-trip
   the point $(1,2,3)^\top$ m from IMU to camera and back.
3. Repeat the optical-axis calculation for `cam1`. Explain the similarity.

??? success "Solution"
    Multiply camera basis vectors by $R^\top$. The result for camera $+z$
    is the third **row** of $R$ written as a column. Camera $+x$ comes
    from the first row.

    For `cam0`, optical forward is approximately $(-0.030,-0.999,0.034)$
    in IMU axes, near IMU $-y$. Image-right is
    $(-1.000,0.030,-0.009)$, near IMU $-x$. For `cam1`, optical forward
    is $(-0.030,-0.999,-0.013)$, also near IMU $-y$. The two cameras in
    this rig look in nearly the same direction.

    Run the checks with the full-precision entries from the calibration file.

    ```python
    from pathlib import Path

    import numpy as np
    import yaml

    calibration = Path("examples/week1/tmu/tum_vi/kalibr_imucam_chain.yaml")
    # Skip the OpenCV-specific YAML version directive.
    _, _, yaml_text = calibration.read_text().partition("\n")
    transform = np.array(yaml.safe_load(yaml_text)["cam0"]["T_cam_imu"])
    rotation = transform[:3, :3]
    offset = transform[:3, 3]

    point_imu = np.array([1.0, 2.0, 3.0])
    point_camera = rotation @ point_imu + offset
    print(np.round(point_camera, 3))
    np.testing.assert_allclose(rotation.T @ rotation, np.eye(3), atol=1e-8)
    np.testing.assert_allclose(np.linalg.det(rotation), 1, atol=1e-8)
    np.testing.assert_allclose(
        rotation.T @ (point_camera - offset), point_imu, atol=1e-8,
    )
    ```

    The camera-frame point for `cam0` is approximately
    $(-0.919,-3.107,-1.994)$ m. Its negative camera $z$ puts it behind
    the camera.

---

## Read the OpenVINS source

1. In [`IMU.h`](https://github.com/rpng/open_vins/blob/master/ov_core/src/types/IMU.h),
   follow the IMU pose rotation. The matrix $R_{I\leftarrow G}$ maps global
   vectors into IMU axes. Its transpose maps IMU vectors into global axes.
2. In [`quat_ops.h`](https://github.com/rpng/open_vins/blob/master/ov_core/src/utils/quat_ops.h),
   find `quat_2_Rot`. This conversion uses JPL with the scalar last. To
   apply an OpenVINS state rotation, use the returned matrix with the direction
   you need. Scalar-last storage alone does not identify the convention.
3. In [`VioManagerOptions.h`](https://github.com/rpng/open_vins/blob/master/ov_msckf/src/core/VioManagerOptions.h),
   find the request for `T_imu_cam` into `T_CtoI`, then follow how it becomes
   state calibration $R_{C\leftarrow I},\mathbf t_{C\leftarrow I}$.
   The [YAML parser](https://github.com/rpng/open_vins/blob/master/ov_core/src/utils/opencv_yaml_parse.h)
   accepts the alternative `T_cam_imu` field and inverts it when the requested
   field is absent, as in the course's TUM VI calibration.

---

## Exercises

1. At $45^\circ$ yaw, express a 3 m/s nose-following velocity in world axes.
   Read the corresponding points on the plot. Then express a fixed eastward
   3 m/s velocity in body axes.

    ??? success "Solution"
        Nose-following world velocity is
        $(3/\sqrt{2},3/\sqrt{2},0)\approx(2.12,2.12,0)$ m/s.
        Fixed eastward velocity in body axes is
        $(3/\sqrt{2},-3/\sqrt{2},0)\approx(2.12,-2.12,0)$ m/s.

2. In the demo, apply a scalar-last Hamilton quaternion for a
   $-90^\circ$ yaw to body forward. Predict the world result before running.

    ??? success "Solution"
        Use $(0,0,-\sqrt{2}/2,\sqrt{2}/2)$.
        `rotate_xyzw` maps $(3,0,0)$ to approximately $(0,-3,0)$ m/s.
        The negative turn points the nose south.

3. Convert $(4,-2,1)^\top$ m/s from NED to ENU. Then suppose the
   estimator's local $+x$ points north and $+z$ points up.
   Where does its local $+y$ point if the frame is right-handed?

    ??? success "Solution"
        ENU velocity is $(-2,4,-1)^\top$ m/s. Local $+y$ points west
        because north crossed with west points up. The estimator axes
        therefore have a $+90^\circ$ yaw relative to ENU.

4. Sketch both sets of camera axes. Assume the forward camera looks along
   body $+x$, the downward camera looks along body $-z$, and image-right
   points toward the drone's right in both mounts. Where does image-down point?

    ??? success "Solution"
        Both cameras have $+x_C=-y_B$. Use
        $\hat{\mathbf y}_C=\hat{\mathbf z}_C\times\hat{\mathbf x}_C$.
        Image-down points along body $-z$ for the forward mount and body
        $-x$ for the downward mount. These directions form the second
        column of each camera-to-body rotation matrix.

[Continue to camera projection](../../week2/index.md#module-04-camera-projection)
