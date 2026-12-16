---
tags:
  - course
  - roadmap
  - evaluation
---

# Roadmap

Compare the two camera mounts on the same Mid-Air flights. Estimate the velocity
of the **IMU origin** in m/s and report **accuracy and availability** together.
Each mount runs in its own OpenVINS instance, using one camera and the same
measured IMU stream.

## Milestones

| Week | Milestone | Evidence to collect before moving on |
| --- | --- | --- |
| [1](syllabus.md#week-1) | Inspect OpenVINS output and Mid-Air input | A simulator velocity trace with the first valid estimate marked, a paired image viewer and a checked sensor timeline |
| [2](syllabus.md#week-2) | Define the frames and projection | Two mount calibrations with checked optical axes, off-axis directions, translations and pixel projections |
| [3](syllabus.md#week-3) | Connect image motion to scene geometry | Flow predictions, annotated clips and track statistics for both views |
| [4](syllabus.md#week-4) | Understand inertial drift and startup | A drift plot, candidate initialization windows and predefined startup failure criteria |
| [5](syllabus.md#week-5) | Trace visual correction to the velocity state | A worked Kalman update, a checked nullspace example and a source walkthrough |
| [6](syllabus.md#week-6) | Replay the development flight | Validated sensor streams, two independent velocity and event logs, and a repeatability check |
| [7](syllabus.md#week-7) | Verify scoring and diagnose failures | Known-answer evaluator tests, paired error plots, outage review and sensitivity results |
| [8](syllabus.md#week-8) | Evaluate the held-out flight and runtime | Separate flight reports, a PC timing benchmark and a conditional mount recommendation |


## Reference material

| Resource | Purpose |
|---|---|
| [OpenVINS GitHub](https://github.com/rpng/open_vins) | Source code |
| [OpenVINS documentation](https://docs.openvins.com/) | Technical reference |
| [Mathematical derivations](https://docs.openvins.com/pages.html) | Algorithm theory |
| [Standalone installation](https://docs.openvins.com/gs-installing-free.html) | C++ integration |
| [Mid-Air dataset](https://midair.ulg.ac.be/download.html) | Main practical dataset |
| [Mid-Air sensor specifications](https://midair.ulg.ac.be/tech_specs.html) | Calibration |
| [OpenVINS calibration guide](https://docs.openvins.com/gs-calibration.html) | Real sensor preparation |
# Roadmap
