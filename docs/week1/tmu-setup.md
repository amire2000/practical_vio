# TMU

## Download
```bash
wget http://vision.in.tum.de/tumvi/exported/euroc/512_16/dataset-corridor1_512_16.tar
tar -xvf dataset-corridor1_512_16.tar
```

```
├── dso
│   ├── cam0
│   ├── cam1
│   ├── camchain.yaml
│   ├── gt_imu.csv
│   ├── imu_config.yaml
│   └── imu.txt
└── mav0
    ├── cam0
    ├── cam1
    ├── imu0
    └── mocap0
```

| Folder or file | Contents |
|---|---|
| `mav0/cam0` | Camera 0 images and a `data.csv` that maps timestamps to image filenames |
| `mav0/cam1` | Camera 1 images and timestamps. Leave this unused for monocular replay. |
| `mav0/imu0` | Timestamped gyroscope and accelerometer readings |
| `mav0/mocap0` | Motion-capture reference poses. Corridor 1 has coverage near the start and end. ([cvai.cit.tum.de][1]) |
| `dso/` | Another export of the sequence for DSO-style tools. It contains camera data, calibration (`camchain.yaml`, `imu_config.yaml`), IMU readings (`imu.txt`) and reference poses (`gt_imu.csv`). |

[1]: https://cvai.cit.tum.de/_media/spezial/bib/schubert2018vidataset.pdf?utm_source=chatgpt.com#page=1 "The TUM VI Benchmark for Evaluating Visual-Inertial Odometry"

### imu0

mav0/imu0/data.csv

| Columns | Meaning | Units |
|---|---|---|
| `timestamp` | Measurement time | ns |
| `w_RS_S_x`, `_y`, `_z` | Gyroscope angular rates along the three IMU axes | rad/s |
| `a_RS_S_x`, `_y`, `_z` | Accelerometer specific force along the three IMU axes. A stationary IMU still measures a force with magnitude near \(g\). | m/s² |

### mocap0

mav0/mocap0/data.csv

| Columns | Meaning | Units |
|---|---|---|
| `timestamp` | Reference pose time | ns |
| `p_RS_R_x`, `_y`, `_z` | XYZ position in the motion-capture reference frame | m |
| `q_RS_w`, `q_RS_x`, `q_RS_y`, `q_RS_z` | Orientation quaternion. `w` is the scalar component. | Unitless |


---

# Run 

The `run_tumvi` adapter replays the TUM VI camera and IMU streams through
OpenVINS. It reads timestamps and sensor values from `mav0`, converts camera
images to the format expected by the estimator, and writes estimated IMU
position and velocity to a CSV file. The motion-capture file stays outside the
estimator and is used afterward by `compare_tumvi.py` to align and evaluate the
result.

![](images/tmu_adapter_flow.png)

Check [Adapter](tmu-adapter.md) for more details.

The adapter folder contains these source, configuration, and evaluation files.
The `build/` directory and CSV outputs are generated when you compile and run
the replay.

| File | Short description |
|---|---|
| `CMakeLists.txt` | Finds OpenVINS and its dependencies, then builds `run_tumvi`. |
| `run_tumvi.cpp` | Reads TUM VI IMU and camera data, feeds OpenVINS, and writes estimates. |
| `compare_tumvi.py` | Aligns estimates with motion-capture data and reports comparison metrics. |
| `TUMVI_REPLAY.md` | Standalone command reference for building, replaying, and evaluating TUM VI. |
| `tum_vi/estimator_config.yaml` | Monocular OpenVINS settings for the TUM VI replay. |
| `tum_vi/kalibr_imu_chain.yaml` | IMU noise, calibration, and update-rate settings. |
| `tum_vi/kalibr_imucam_chain.yaml` | Camera model, intrinsics, extrinsics, and camera–IMU calibration. |
| `tum_vi/mask_tumvi0.png` | Camera 0 image mask used by the estimator. |
| `tum_vi/mask_tumvi1.png` | Camera 1 image mask kept with the calibration set. |
| `tum_vi/mask_tumvi0.xcf` | Editable source image for the camera 0 mask. |
| `tum_vi/mask_tumvi1.xcf` | Editable source image for the camera 1 mask. |


```bash
#dataset=/absolute/path/to/dataset-corridor1_512_16
dataset=$HOME/datasets/dataset-corridor1_512_16
./build/run_tumvi \
    "$dataset" \
    "$PWD/tum_vi/estimator_config.yaml" \
    "$PWD/result.csv"

```


### Compare the result with ground truth

```bash
uv run compare_tumvi.py result.csv ~/datasets/dataset-corridor1_512_16/mav0/mocap0/data.csv 
```

![alt text](images/tmu_result.png)

Continue with the [TUM VI adapter walkthrough](tmu-adapter.md) to trace the
dataset reader, configuration, estimator feed, output CSV, and CMake target.

---

## Reference and other source
- [TMU Visual Inertial Dataset](https://cvg.cit.tum.de/data/datasets/visual-inertial-dataset)
- [Accord](https://be2rlab.github.io/accord-website/#map=euroc,V1_01_easy,ours,,image)
