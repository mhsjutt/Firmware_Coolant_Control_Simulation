EAE_Firmware – Cooling Loop Firmware Simulation
Overview

This project simulates the firmware logic for a mobile cooling system controlling:
    Inverter
    DC-DC converter
    Radiator fan
    PWM water pump

The system includes:
    2 temperature sensors (hot loop & cold loop)
    1 pressure sensor
    1 level switch
    Ignition input
    PID pump control
    Radiator fan ON/OFF logic
    State machine
    CAN bus simulation
    Safety interlocks
    Unit testing (GoogleTest)
    System Architecture
    Pump speed controlled via PID on hot loop temperature
    Radiator fan controlled via hysteresis on cold loop temperature

Safety shutdown on:
    Low coolant level
    Pressure out of range
    Sensor invalid
    Overtemperature

State Machine:
INIT → STANDBY → RUNNING → FAULT → SHUTDOWN

Build Instructions (MSYS2 / Linux)
    mkdir build
    cd build
    cmake -G "MinGW Makefiles" -DBUILD_TESTS=ON ..
    mingw32-make

Run firmware:

    ./firmware.exe --setpointC 60 --durationS 20

Run tests:
    ctest --output-on-failure

Command Line Arguments
    Argument	Description
    --setpointC	Hot loop temperature target
    --fanOnC	Fan ON threshold
    --fanOffC	Fan OFF threshold
    --pMin	Minimum pressure
    --pMax	Maximum pressure
    --hotMaxC	Overtemperature trip
    --durationS	Simulation runtime

Notes

Fake sensor values are emulated in io_sim.cpp
CAN bus communication simulated in can_bus.cpp
Designed for demonstration of embedded firmware architecture
Built with CMake and GCC (MSYS2 compatible)