cmake_minimum_required(VERSION 3.16)
project(EAE_Firmware)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build unit tests" ON)
option(STATIC_BUILD "Static link (no shipped deps)" OFF)

include_directories(include)

# Core library (all logic except main)
add_library(eae_core
    src/pid.cpp
    src/safety.cpp
    src/state_machine.cpp
    src/can_bus.cpp
    src/io_sim.cpp
    src/controller.cpp
)

# Main firmware executable
add_executable(firmware
    src/main.cpp
)

target_link_libraries(firmware PRIVATE eae_core)

if (STATIC_BUILD)
    set_target_properties(firmware PROPERTIES LINK_FLAGS "-static")
endif()

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()