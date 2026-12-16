# TUM VI adapter and build target

By the end, you will be able to:

- describe the **[adapter boundary](#the-adapter-boundary)** between TUM VI and OpenVINS;
- trace **[timestamp normalization](#read-and-normalize-the-imu-stream)** from nanoseconds to seconds;
- explain **[camera–IMU synchronization](#synchronize-the-camera-and-imu)**;
- explain the **[monocular configuration](#configuration-for-this-adapter)**;
- read the **[CMake target](#the-cmake-target)** that builds the adapter.

This lesson follows the [TMU setup](tmu-setup.md). The source is
[run_tumvi.cpp](https://github.com/amire2000/practical_vio/blob/master/examples/week1/tmu/run_tumvi.cpp),
and the build target is
[examples/week1/tmu/CMakeLists.txt](https://github.com/amire2000/practical_vio/blob/master/examples/week1/tmu/CMakeLists.txt).

---

## The adapter boundary

The adapter translates TUM VI files into typed OpenVINS sensor messages. It
checks paths, units, ordering, timestamps, image format, and output rows.
OpenVINS owns propagation, tracking, initialization, filtering, and state
estimation.

~~~mermaid
flowchart LR
    A[TUM VI mav0 files] --> B[CSV and image reader]
    B --> C[Normalized IMU samples and grayscale frames]
    C --> D[OpenVINS VioManager]
    D --> E[Estimate CSV]
    F[Motion capture poses] --> G[Python evaluator]
    E --> G
~~~

![TUM VI adapter flow from dataset files through OpenVINS to Python comparison.](images/tmu_adapter_flow.png)

Motion capture stays outside the estimator. Feeding it into OpenVINS would turn
the reference into an estimator measurement and hide the error being measured.

---

## run_tumvi.cpp at a glance

The program has one input contract and one output contract.

~~~text
run_tumvi <dataset-root> <estimator.yaml> <estimate.csv>

dataset-root + estimator.yaml  ->  OpenVINS estimator  ->  estimate.csv
~~~

The output columns are <code>timestamp_ns, px, py, pz, vx, vy, vz</code>.
Position is in meters, velocity is in meters per second, and the state belongs
to the IMU origin in OpenVINS's local global frame.

<details>
<summary>Open the complete adapter source</summary>

~~~cpp
--8<-- "examples/week1/tmu/run_tumvi.cpp"
~~~
</details>

### Check the command-line contract

<code>main</code> requires exactly three arguments after the executable. It
returns an error before opening dataset files when the contract is wrong. The
<code>try</code> block turns file, numeric, OpenCV, and estimator failures into
one readable error message.

~~~cpp
if (argc != 4) {
    std::cerr << "Usage: run_tumvi <dataset-root> <estimator.yaml> <estimate.csv>\n";
    return 1;
}
~~~

### Read and normalize the IMU stream

<code>open_input</code> checks that each required file opens. <code>next_csv_row</code>
skips blank and comment lines, then splits a row at commas. The IMU loop requires
seven fields, rejects non-increasing timestamps, and maps gyro fields to
<code>wm</code> and accelerometer fields to <code>am</code>.

TUM VI timestamps are integer nanoseconds. OpenVINS receives seconds. The
adapter subtracts the first IMU timestamp before converting to seconds. This
preserves local timing while avoiding large absolute floating-point values.

~~~cpp
sample.timestamp = static_cast<double>(stamp - epoch_ns) * 1e-9;
sample.wm(axis) = std::stod(fields[1 + axis]);
sample.am(axis) = std::stod(fields[4 + axis]);
~~~

The adapter requires at least two IMU samples because one sample cannot
establish a propagation interval.

<div class="quiz" data-answer="b">
<p><strong>Checkpoint</strong> Why subtract the first IMU timestamp?</p>
<label><input type="radio" name="tmu-time" value="a"> To remove accelerometer bias</label><br>
<label><input type="radio" name="tmu-time" value="b"> To create a small local time origin in seconds</label><br>
<label><input type="radio" name="tmu-time" value="c"> To convert meters into seconds</label>
<br><button class="quiz-check" type="button">Check answer</button>
<p class="quiz-result"></p>
</div>

### Load the estimator

<code>YamlParser</code> reads the estimator YAML and its referenced calibration
files. <code>VioManagerOptions</code> converts those values into OpenVINS
options. The adapter stops if parsing fails, then disables subscription threads
because this executable feeds measurements directly in one loop.

~~~cpp
auto parser = std::make_shared<ov_core::YamlParser>(argv[2]);
ov_msckf::VioManagerOptions options;
options.print_and_load(parser);
if (!parser->successful()) throw std::runtime_error("Invalid OpenVINS config");
~~~

### Initialize from the configured state

The adapter constructs <code>VioManager</code> and obtains the camera-to-IMU
offset from the loaded state. It initializes OpenVINS from the first available
state before replaying measurements. This creates a known-answer simulator-style
start. A real replay must initialize from sensor measurements instead.

### Synchronize the camera and IMU

For each camera row, the adapter converts the camera timestamp to local seconds.
OpenVINS's state timestamp is on the camera clock. The calibrated offset describes
the relationship to the IMU clock:

$$t_{IMU} = t_{camera} + \Delta t_{camera\rightarrow IMU}$$

The adapter feeds IMU samples through the first sample after that time, then
feeds the corresponding image. The estimator therefore has inertial information
covering the camera update.

<div class="quiz" data-answer="c">
<p><strong>Checkpoint</strong> What does the adapter add to a camera timestamp?</p>
<label><input type="radio" name="tmu-offset" value="a"> Image width</label><br>
<label><input type="radio" name="tmu-offset" value="b"> Gravity magnitude</label><br>
<label><input type="radio" name="tmu-offset" value="c"> The calibrated camera-to-IMU time offset</label>
<br><button class="quiz-check" type="button">Check answer</button>
<p class="quiz-result"></p>
</div>

### Convert and feed each image

<code>cam0/data.csv</code> supplies a timestamp and filename. The adapter
resolves the filename under <code>mav0/cam0/data</code>, decodes it with OpenCV,
and accepts a 16-bit grayscale PNG or an 8-bit grayscale image. A 16-bit image
is scaled by <code>1 / 256</code>. The fixed 512 × 512 check keeps image geometry
consistent with calibration.

The camera message uses sensor ID <code>0</code>, the image, and an all-zero mask.
OpenVINS then owns feature detection and tracking.

### Export the state

After the camera update, the adapter skips rows until OpenVINS has initialized
and the state timestamp advances. It adds the time offset to report output on
the IMU clock, then writes position and velocity beside the timestamp.

The evaluator performs frame alignment and scoring. The adapter does not use
motion capture to modify the estimate.

---

## Configuration for this adapter

The full example is
[estimator_config.yaml](https://github.com/amire2000/practical_vio/blob/master/examples/week1/tmu/tum_vi/estimator_config.yaml).
The four settings below make the baseline match <code>run_tumvi.cpp</code> and
the single-camera TUM VI replay.

| Setting | Value | Reason |
|---|---:|---|
| <code>max_cameras</code> | <code>1</code> | Build a one-camera state for <code>cam0</code>. |
| <code>use_stereo</code> | <code>false</code> | Do not form stereo constraints from <code>cam1</code>. |
| <code>downsample_cameras</code> | <code>false</code> | Preserve calibrated 512 × 512 geometry and intrinsics. |
| <code>calib_cam_timeoffset</code> | <code>false</code> | Hold the calibrated camera–IMU offset fixed. |

<code>calib_cam_timeoffset: false</code> does not erase the offset. The value
is still read from <code>kalibr_imucam_chain.yaml</code> and used for
synchronization. It prevents OpenVINS from optimizing that value during replay.

The estimator references the IMU and camera calibration files, the camera
calibration declares 512 × 512 resolution, and the adapter sends only camera
ID <code>0</code>. Enabling downsampling requires matching intrinsic and mask
changes. Setting <code>max_cameras</code> to <code>2</code> requires the adapter
to feed <code>cam1</code> and valid stereo calibration.

<details>
<summary>Open the replay configuration</summary>

~~~yaml
--8<-- "examples/week1/tmu/tum_vi/estimator_config.yaml"
~~~
</details>

<div class="quiz" data-answer="a">
<p><strong>Checkpoint</strong> What does <code>calib_cam_timeoffset: false</code> mean?</p>
<label><input type="radio" name="tmu-config" value="a"> Use the calibrated offset but do not optimize it online</label><br>
<label><input type="radio" name="tmu-config" value="b"> Ignore all timestamp offsets</label><br>
<label><input type="radio" name="tmu-config" value="c"> Disable the IMU stream</label>
<br><button class="quiz-check" type="button">Check answer</button>
<p class="quiz-result"></p>
</div>

---

## The CMake target

<details>
<summary>Open the complete CMakeLists.txt</summary>

~~~cmake
--8<-- "examples/week1/tmu/CMakeLists.txt"
~~~
</details>

Read the file as a dependency graph:

1. <code>cmake_minimum_required</code> and <code>project</code> establish a
   C++ project with a minimum CMake version.
2. <code>find_package</code> locates Eigen, OpenCV, Ceres, and Boost. The second
   Boost call requests the <code>filesystem</code> component. The first generic
   Boost call is redundant but harmless.
3. <code>find_path</code> locates OpenVINS headers by searching for
   <code>core/VioManager.h</code>. <code>find_library</code> locates the installed
   <code>ov_msckf_lib</code> shared library.
4. <code>add_executable</code> creates <code>run_tumvi</code> from
   <code>run_tumvi.cpp</code>.
5. <code>target_compile_features</code> requires C++17 for
   <code>std::filesystem</code>.
6. <code>target_include_directories</code> exposes dependency headers.
7. <code>target_link_libraries</code> supplies OpenVINS, Eigen, Ceres, OpenCV,
   and Boost Filesystem to the linker.

~~~mermaid
flowchart TD
    C[CMakeLists.txt] --> D[Dependencies]
    D --> E[Headers and include paths]
    D --> F[Libraries and link paths]
    C --> G[run_tumvi executable]
    E --> G
    F --> G
~~~

Build and run the target from the adapter directory:

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target run_tumvi -j2
./build/run_tumvi \
    "$HOME/datasets/dataset-corridor1_512_16" \
    "$PWD/tum_vi/estimator_config.yaml" \
    "$PWD/result.csv"
~~~

The existing target builds with the configured OpenVINS include path and
library. If <code>find_path</code> or <code>find_library</code> fails on another
machine, install OpenVINS or provide its CMake search prefix.

---

## Exercise

Change one of the four baseline settings, rebuild <code>run_tumvi</code>, and
predict the effect before running it. Restore the baseline after each trial.
Record the setting, expected effect, command output, and whether the output CSV
still contains advancing states.

The next topic is
[comparison against motion capture](tmu-setup.md#compare-the-result-with-ground-truth).

