#include <cstddef>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <Eigen/Core>

#include "core/VioManager.h"
#include "core/VioManagerOptions.h"
#include "sim/Simulator.h"
#include "state/State.h"
#include "types/IMU.h"
#include "utils/opencv_yaml_parse.h"
#include "utils/print.h"
#include "utils/sensor_data.h"

struct SimulatedFrame {
    double timestamp = 0.0;
    std::vector<int> camera_ids;
    std::vector<std::vector<std::pair<std::size_t, Eigen::VectorXf>>> features;
};

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <config.yaml> <output.csv>\n";
        return 1;
    }

    auto parser = std::make_shared<ov_core::YamlParser>(argv[1]);
    std::string verbosity = "INFO";
    parser->parse_config("verbosity", verbosity);
    ov_core::Printer::setPrintLevel(verbosity);

    ov_msckf::VioManagerOptions options;
    options.print_and_load(parser);
    options.print_and_load_simulation(parser);
    if (!parser->successful()) {
        std::cerr << "Could not load the OpenVINS configuration\n";
        return 1;
    }

    // Construct the simulator first. It can perturb the estimator's
    // starting calibration if the YAML enables that option.
    ov_msckf::Simulator simulator(options);
    ov_msckf::VioManager estimator(options);
    const double true_offset = simulator.get_true_parameters().calib_camimu_dt;

    // Seed the estimator from simulation truth at startup.
    Eigen::Matrix<double, 17, 1> initial_state;
    if (!simulator.get_state(simulator.current_timestamp(), initial_state)) {
        std::cerr << "Could not obtain the initial simulator state\n";
        return 1;
    }
    initial_state(0) -= true_offset;  // IMU clock -> camera clock
    estimator.initialize_with_gt(initial_state);

    std::ofstream csv(argv[2]);
    if (!csv) {
        std::cerr << "Could not open output file: " << argv[2] << '\n';
        return 1;
    }
    csv << "time_s,est_px,est_py,est_pz,est_vx,est_vy,est_vz,"
           "gt_px,gt_py,gt_pz,gt_vx,gt_vy,gt_vz\n";
    csv << std::fixed << std::setprecision(9);

    std::deque<SimulatedFrame> pending_frames;
    double latest_imu_time = -std::numeric_limits<double>::infinity();
    double last_state_time = -std::numeric_limits<double>::infinity();
    std::size_t rows = 0;

    while (simulator.ok()) {
        ov_core::ImuData imu;
        if (simulator.get_next_imu(imu.timestamp, imu.wm, imu.am)) {
            estimator.feed_measurement_imu(imu);
            latest_imu_time = imu.timestamp;
        }

        SimulatedFrame frame;
        if (simulator.get_next_cam(
                frame.timestamp, frame.camera_ids, frame.features)) {
            pending_frames.push_back(std::move(frame));
        }

        while (!pending_frames.empty()) {
            const auto state = estimator.get_state();
            const auto& next = pending_frames.front();

            // Wait for an IMU sample beyond the camera update time.
            const double estimated_offset = state->_calib_dt_CAMtoIMU->value()(0);
            if (latest_imu_time <= next.timestamp + estimated_offset) {
                break;
            }

            estimator.feed_measurement_simulation(
                next.timestamp, next.camera_ids, next.features);
            pending_frames.pop_front();

            if (!estimator.initialized() || state->_timestamp <= last_state_time) {
                continue;
            }

            const double time_imu = state->_timestamp + true_offset;
            Eigen::Matrix<double, 17, 1> truth;
            if (!simulator.get_state(time_imu, truth)) {
                continue;
            }

            const auto p = state->_imu->pos();
            const auto v = state->_imu->vel();
            csv << time_imu << ','
                << p.x() << ',' << p.y() << ',' << p.z() << ','
                << v.x() << ',' << v.y() << ',' << v.z() << ','
                << truth(5) << ',' << truth(6) << ',' << truth(7) << ','
                << truth(8) << ',' << truth(9) << ',' << truth(10) << '\n';

            last_state_time = state->_timestamp;
            ++rows;
        }
    }

    csv.flush();
    if (!csv || rows == 0) {
        std::cerr << "No usable comparison data was written\n";
        return 1;
    }

    std::cout << "Wrote " << rows << " paired samples to " << argv[2] << '\n';
    return 0;
}