cmake_minimum_required(VERSION 3.16)

project(L3GD20_I3G4250D)

add_library(L3GD20_I3G4250D INTERFACE)

target_include_directories(L3GD20_I3G4250D INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)
