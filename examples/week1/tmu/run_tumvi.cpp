#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/core.hpp>

#include "core/VioManager.h"
#include "core/VioManagerOptions.h"
#include "state/State.h"
#include "types/IMU.h"
#include "utils/opencv_yaml_parse.h"
#include "utils/sensor_data.h"

namespace fs = std::filesystem;

std::ifstream open_input(const fs::path& path) {
    std::ifstream stream(path);
    if (!stream) throw std::runtime_error("Cannot open " + path.string());
    return stream;
}

bool next_csv_row(std::ifstream& stream, std::vector<std::string>& fields) {
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        fields.clear();
        std::istringstream row(line);
        std::string field;
        while (std::getline(row, field, ',')) fields.push_back(field);
        return true;
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Usage: run_tumvi <dataset-root> <estimator.yaml> <estimate.csv>\n";
        return 1;
    }

    try {
        const fs::path mav = fs::path(argv[1]) / "mav0";
        auto imu_file = open_input(mav / "imu0/data.csv");
        auto camera_file = open_input(mav / "cam0/data.csv");
        std::vector<std::string> fields;
        std::vector<ov_core::ImuData> imu_samples;
        std::int64_t epoch_ns = 0;
        std::int64_t previous_imu_ns = 0;

        while (next_csv_row(imu_file, fields)) {
            if (fields.size() != 7) throw std::runtime_error("IMU row must have seven columns");
            const std::int64_t stamp = std::stoll(fields[0]);
            if (imu_samples.empty()) epoch_ns = stamp;
            else if (stamp <= previous_imu_ns) throw std::runtime_error("IMU timestamps must increase");
            previous_imu_ns = stamp;
            ov_core::ImuData sample;
            sample.timestamp = static_cast<double>(stamp - epoch_ns) * 1e-9;
            for (int axis = 0; axis < 3; ++axis) {
                sample.wm(axis) = std::stod(fields[1 + axis]);
                sample.am(axis) = std::stod(fields[4 + axis]);
            }
            imu_samples.push_back(sample);
        }
        if (imu_samples.size() < 2) throw std::runtime_error("Need at least two IMU samples");

        auto parser = std::make_shared<ov_core::YamlParser>(argv[2]);
        ov_msckf::VioManagerOptions options;
        options.print_and_load(parser);
        if (!parser->successful()) throw std::runtime_error("Invalid OpenVINS config");
        if (options.state_options.num_cameras != 1 || options.use_stereo)
            throw std::runtime_error("Use max_cameras: 1 and use_stereo: false");
        options.use_multi_threading_subs = false;
        options.use_multi_threading_pubs = false;
        ov_msckf::VioManager estimator(options);

        std::ofstream csv(argv[3]);
        if (!csv) throw std::runtime_error("Cannot open output CSV");
        csv << "timestamp_ns,px,py,pz,vx,vy,vz\n" << std::setprecision(12);
        std::size_t next_imu = 0;
        std::size_t written = 0;
        double last_logged_time = -1.0;

        while (next_csv_row(camera_file, fields)) {
            if (fields.size() < 2) throw std::runtime_error("Camera row needs a timestamp and filename");
            const std::int64_t camera_ns = std::stoll(fields[0]);
            const double camera_time = static_cast<double>(camera_ns - epoch_ns) * 1e-9;
            const auto state = estimator.get_state();
            const double imu_time = camera_time + state->_calib_dt_CAMtoIMU->value()(0);
            if (imu_time < imu_samples.front().timestamp) continue;
            if (imu_time >= imu_samples.back().timestamp) break;

            // Feed up to and including the first IMU sample after the camera time.
            while (next_imu < imu_samples.size()) {
                if (next_imu > 0 && imu_samples[next_imu - 1].timestamp > imu_time) break;
                estimator.feed_measurement_imu(imu_samples[next_imu++]);
            }

            const fs::path image_path = mav / "cam0/data" / fields[1];
            cv::Mat image = cv::imread(image_path.string(), cv::IMREAD_UNCHANGED);
            if (image.empty()) throw std::runtime_error("Cannot decode " + image_path.string());
            if (image.type() == CV_16UC1) {
                image.convertTo(image, CV_8UC1, 1.0 / 256.0);
            } else if (image.type() != CV_8UC1) {
                throw std::runtime_error("Expected a grayscale PNG: " + image_path.string());
            }
            if (image.cols != 512 || image.rows != 512)
                throw std::runtime_error("Expected the calibrated 512 x 512 TUM VI stream");

            ov_core::CameraData camera;
            camera.timestamp = camera_time;
            camera.sensor_ids.push_back(0);
            camera.images.push_back(image);
            camera.masks.push_back(cv::Mat::zeros(image.size(), CV_8UC1));
            estimator.feed_measurement_camera(camera);

            if (!estimator.initialized() || state->_timestamp != camera_time ||
                state->_timestamp <= last_logged_time) continue;

            // The state timestamp is on the camera clock. Report it on the IMU clock.
            const auto offset_ns = static_cast<std::int64_t>(
                std::llround(state->_calib_dt_CAMtoIMU->value()(0) * 1e9));
            const auto p = state->_imu->pos();
            const auto v = state->_imu->vel();
            csv << camera_ns + offset_ns << ',' << p.x() << ',' << p.y() << ',' << p.z()
                << ',' << v.x() << ',' << v.y() << ',' << v.z() << '\n';
            last_logged_time = state->_timestamp;
            ++written;
        }
        csv.flush();
        if (!csv || written == 0) throw std::runtime_error("No usable states written. Check initialization and input timing.");
        std::cout << "Wrote " << written << " states to " << argv[3] << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
