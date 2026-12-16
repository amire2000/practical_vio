# Build OpenVINS
Build standalone OpenVINS using cmake and running its built-in simulation

```bash
sudo apt update

sudo apt install -y \
    git \
    build-essential \
    cmake \
    ninja-build \
    libeigen3-dev \
    libboost-all-dev \
    libceres-dev \
    libopencv-dev
```

| Library | Purpose |
|---|---|
| Eigen | Matrix and vector operations |
| Boost | C++ utilities |
| Ceres | Nonlinear optimization |
| OpenCV | Computer vision |
| CMake | Build configuration |
| Ninja | Build execution |


## Clone and Build

### Clone
```bash
mkdir -p ~/openvins_ws/src

cd ~/openvins_ws/src

git clone https://github.com/rpng/open_vins.git

cd open_vins
```

#### Understand the repository
| Directory | Responsibility | Learning priority |
|---|---|---|
| `ov_core` | Core mathematics, camera models and feature tracking | High |
| `ov_init` | Estimator initialization | Medium |
| `ov_msckf` | Main VIO estimator | Essential |
| `ov_eval` | Evaluation tools | Later |
| `ov_data` | Simulation trajectories and data | High |
| `config` | Estimator configurations | Essential |

### Build

```bash
cd src/open_vins/ov_msckf
```

```bash
cmake -S . -B build \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DENABLE_ROS=OFF \
    -DBUILD_OV_EVAL=OFF \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

```bash
cmake --build build -j4
```

### Verify

```bash
find build -type f -executable -name "run_simulation"
```

---

## TODO: explain why start with ov_msckf

---

## Simulation

The idea of run_simulation is to test whether OpenVINS can recover motion when you already know the correct answer.


!!! info "extend run_simulation"
    I extend the simulator to save csv file and add python script to parse and show the graphs 
    

```
OpenVINS simulator
    ↓
estimated state file
ground-truth state file
    ↓
Python parser
    ↓
position and velocity plots
RMSE comparison
```

We will use:

- One camera.
- One IMU.
- The default trajectory.
- Fixed random seeds.
- No calibration perturbation.
- Position and velocity comparison.


### Trajectory file


#### Understand the trajectory file

```bash
head -5  ov_data/sim/tum_corridor1_512_16_okvis.txt
# t x y z qx qy qz qw
1520531829.301144123 0.672259436 -0.218501133 1.276759521 -0.019439771 -0.003600099 -0.031547971 0.999307083
1520531829.351145983 0.671614892 -0.218967680 1.277626703 -0.019631784 -0.008996702 -0.039290350 0.998994637
1520531829.401154995 0.671787664 -0.218905990 1.280051949 -0.018344784 -0.013736629 -0.041560100 0.998873045
1520531829.451156855 0.672631357 -0.218859889 1.281237122 -0.014714785 -0.017050501 -0.040123465 0.998940934
```


| Column | Meaning |
|---:|---|
| 1 | Time in seconds |
| 2 | Position X in meters |
| 3 | Position Y in meters |
| 4 | Position Z in meters |
| 5 | Quaternion X |
| 6 | Quaternion Y |
| 7 | Quaternion Z |
| 8 | Quaternion W |


The simulator uses this trajectory to generate:

- ground-truth position
- ground-truth velocity
- ground-truth orientation
- synthetic gyroscope
- synthetic accelerometer
- synthetic visual features

![alt text](images/simulator_data_flow.png)

### Config

copy exist one and edit

```

cp \
    config/rpng_sim/estimator_config.yaml \
    config/rpng_sim/my_first_simulation.yaml
```


```yaml title="my_first_simulation.yaml"
use_stereo: false
max_cameras: 1

sim_do_perturbation: false

sim_seed_state_init: 0
sim_seed_preturb: 0
sim_seed_measurements: 0

sim_freq_cam: 10
sim_freq_imu: 400

sim_traj_path: "/home/user/git/open_vins/ov_data/sim/tum_corridor1_512_16_okvis.txt"


```

| Parameter | Meaning |
|---|---|
| `use_stereo: false` | Use monocular visual measurements |
| `max_cameras: 1` | Use one simulated camera |
| `sim_do_perturbation: false` | Do not intentionally perturb calibration |
| `sim_freq_cam: 10` | Camera rate of 10 Hz |
| `sim_freq_imu: 400` | IMU rate of 400 Hz |
| `sim_traj_path` | Input trajectory |


### Run the simulation

!!! warning "run_simulation_ext"
    [custom run simulation](#run_simulation_ext)  
    our custom version create csv file to parse  
    the file describe [here](#csv)
    

```bash
# from open_vins folder
 ./ov_msckf/build/run_simulation_ext \
  config/rpng_sim/my_first_simulation.yaml \
  openvins-state.csv
```

```bash title="parse using python"
uv run examples/week1/run_simulation/view_run_simulation_csv.py \
<path_to>/openvins-state.csv
```

![alt text](images/csv_graph.png)

---

### run_simulation_ext

run_simulation_ext.cpp is a separate ROS-free example that runs OpenVINS and exports estimated and ground-truth position and velocity in the same CSV row. Build it as run_simulation_ext so you can keep using the original run_simulation executable independently.
What the extended example does

1. Takes two arguments, the input YAML and the output CSV path. The YAML still selects the trajectory, camera and IMU settings.
2. Creates a Simulator and a VioManager, then initializes the estimator from simulator ground truth once at startup.
3. Feeds synthetic IMU measurements and camera features to the estimator. It queues camera frames until IMU data covers their update time.
4. When the estimator state advances, it reads the estimated position and velocity and queries the simulator at the same physical instant. It writes a row when both are available.

#### csv

| Columns | Meaning | Units |
|---|---|---|
| `time_s` | Timestamp of the paired sample on the simulator’s IMU clock | s |
| `est_px`, `est_py`, `est_pz` | Estimated XYZ position of the IMU origin in the global frame | m |
| `est_vx`, `est_vy`, `est_vz` | Estimated XYZ velocity of the IMU origin in the global frame | m/s |
| `gt_px`, `gt_py`, `gt_pz` | Reference XYZ position at the same timestamp | m |
| `gt_vx`, `gt_vy`, `gt_vz` | Reference XYZ velocity at the same timestamp | m/s |

!!! info 
    The CSV follows the processed camera updates, so with sim_freq_cam: 10 you’ll typically get about 10 rows per simulated second. Python can calculate est_vx - gt_vx directly within each row, and do the same for every position and velocity component.



#### Code

<details>
<summary>run_simulation_ext.cpp</summary>
```
--8<-- "examples/week1/run_simulation/run_simulation_ext.cpp"
```
</details>


#### Add target 

```cmake title="cmake/ros1.cmake"
add_executable(run_simulation_ext src/run_simulation_ext.cpp)
target_link_libraries(run_simulation_ext ov_msckf_lib ${thirdparty_libraries})
install(TARGETS run_simulation_ext
        ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
        LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
        RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)
```