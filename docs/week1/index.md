# Week 1 — Introduction and dataset

## Module 01 — Understanding Visual-Inertial Odometry


| Technology | Input | Output |
|---|---|---|
| Optical flow | Consecutive images | Pixel displacement |
| Visual Odometry | Camera images | Relative camera motion |
| Inertial Navigation | IMU | Orientation, velocity, position |
| Visual-Inertial Odometry | Camera + IMU | Metric motion estimation |
| SLAM | Sensors and map observations | Localization and mapping |

---

Understand the strengths and weaknesses of each sensor.

| Property | Camera | IMU |
|---|---|---|
| Measurement frequency | Lower | Higher |
| Metric scale independently | Generally unavailable with monocular vision | Physical acceleration units |
| Sensitive to lighting | Yes | No |
| Sensitive to vibration | Yes | Yes |
| Accumulated drift | Yes | Yes, often rapid |
| Requires visual texture | Yes | No |

---

### Exercises

- Compile OpenVINS standalone.
- Execute the internal simulator.
- Change the configuration to monocular operation.
- Plot the estimated velocity.
- Identify where velocity is stored internally.

---

## Module 02 — Mid-Air dataset

[Mid-Air dataset](https://midair.ulg.ac.be/download.html)

| Sensor | Frequency | Purpose |
|---|---:|---|
| Forward-left RGB | 25 Hz | Forward-camera experiment |
| Downward RGB | 25 Hz | Downward-camera experiment |
| Accelerometer | 100 Hz | Inertial prediction |
| Gyroscope | 100 Hz | Rotation estimation |
| Ground-truth velocity | 100 Hz | Accuracy evaluation |
| Ground-truth attitude | 100 Hz | Diagnostic experiments |

### First application
Build a Python dataset viewer containing:

- Forward image.
- Downward image.
- Accelerometer graph.
- Gyroscope graph.
- Ground-truth velocity graph.
- Synchronized timeline.
This viewer will become your main investigation tool throughout the course.