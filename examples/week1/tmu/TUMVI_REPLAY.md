# Replay TUM VI with standalone OpenVINS

Use the 512 × 512 TUM VI export with `mav0/cam0`, `mav0/imu0` and `mav0/mocap0`. The adapter feeds grayscale images and timestamped IMU measurements to OpenVINS. It lets the estimator initialize from those measurements. Motion capture stays in the Python evaluation.

## Build

From your OpenVINS repository root, copy `run_tumvi.cpp` into `ov_msckf/src/`. Find the CMake file that defines the ROS-free simulator.

```bash
rg -n 'add_executable\(run_simulation' ov_msckf -g 'CMakeLists.txt' -g '*.cmake'
```

Add this target beside it. Mirror any additional include or link options that your checkout gives its existing simulator target.

```cmake
add_executable(run_tumvi src/run_tumvi.cpp)
target_compile_features(run_tumvi PRIVATE cxx_std_17)
target_link_libraries(run_tumvi ov_msckf_lib)
```

```bash
cmake -S ov_msckf -B ov_msckf/build -DENABLE_ROS=OFF -DBUILD_OV_EVAL=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build ov_msckf/build --target run_tumvi -j2
```

## Replay

Copy `config/tum_vi` to `config/tum_vi_mono` and edit its `estimator_config.yaml`. Keep the referenced camera and IMU YAML files alongside it. Set the following keys in the copied estimator config.

```yaml
max_cameras: 1
use_stereo: false
downsample_cameras: false
calib_cam_timeoffset: false
```

The last setting holds the time offset at its calibrated value for this baseline. Keep the TUM VI camera and IMU calibration settings. Use the calibrated TUM VI dataset variant if that is what your config expects.

```bash
dataset=/absolute/path/to/dataset-corridor1_512_16
./ov_msckf/build/run_tumvi "$dataset" \
    config/tum_vi_mono/estimator_config.yaml tumvi-estimate.csv
head -n 3 tumvi-estimate.csv
```

The output contains `timestamp_ns,px,py,pz,vx,vy,vz`. Timestamps use the IMU clock. Position is in meters and velocity in m/s, both for the IMU origin in the estimator's local global frame. Rows start after initialization. The adapter reads 16-bit PNGs as grayscale and maps them to 8-bit with a fixed division by 256.

## Compare against motion capture

```bash
uv run --with numpy --with matplotlib compare_tumvi.py \
    tumvi-estimate.csv "$dataset/mav0/mocap0/data.csv" \
    --csv tumvi-comparison.csv
```

The Python script assumes the mocap poses are already calibrated to the IMU origin and that both world frames are gravity-aligned with the same vertical convention. It fits one yaw and translation using the first three seconds of overlapping initial mocap. It applies that transform to the entire estimate and excludes the fit samples from RMSE. If the initial overlap has insufficient motion, try a longer window with `--align-seconds` or use a TUM VI room sequence. Corridor 1 may initialize after the first mocap segment ends.

The comparison CSV includes estimate and reference position and velocity, segment ID, and a scored flag. Reference velocity comes from numerical differentiation within each mocap segment. Blank reference fields indicate missing coverage. The plot displays the full estimate and the separate mocap intervals.
