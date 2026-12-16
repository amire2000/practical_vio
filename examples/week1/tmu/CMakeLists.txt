cmake_minimum_required(VERSION 3.16)
project(tumvi_replay LANGUAGES CXX)

find_package(Eigen3 REQUIRED)
find_package(OpenCV REQUIRED)
find_package(Ceres REQUIRED)
find_package(Boost REQUIRED)
find_package(Boost REQUIRED COMPONENTS filesystem)

find_path(OPENVINS_INCLUDE_DIR
    NAMES core/VioManager.h
    PATH_SUFFIXES open_vins
    REQUIRED
)

find_library(OPENVINS_LIBRARY
    NAMES ov_msckf_lib
    REQUIRED
)

add_executable(run_tumvi run_tumvi.cpp)
target_compile_features(run_tumvi PRIVATE cxx_std_17)
target_include_directories(run_tumvi PRIVATE
    "${OPENVINS_INCLUDE_DIR}"
    ${OpenCV_INCLUDE_DIRS}
    ${Boost_INCLUDE_DIRS}
)
target_link_libraries(run_tumvi PRIVATE
    "${OPENVINS_LIBRARY}"
    Eigen3::Eigen
    Ceres::ceres
    ${OpenCV_LIBS}
    Boost::filesystem
)


#cmake --install ov_msckf/build --prefix "$HOME/.local/openvins"