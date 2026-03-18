#pragma once
#include <cstdint>
#include <string>

enum class SystemState {
    INIT,
    STANDBY,
    RUNNING,
    FAULT,
    SHUTDOWN
};

struct SensorData {
    bool ignition = false;
    bool level_ok = true;     // from LMC100: true = OK, false = LOW
    double temp_hot_c = 25.0; // e.g., inverter outlet
    double temp_cold_c = 25.0;// e.g., radiator outlet / return
    double pressure_kpa = 120.0;
};

struct ActuatorCmd {
    double pump_pwm_pct = 0.0; // 0..100
    bool fan_on = false;       // radiator fan ON/OFF
};

struct FaultFlags {
    bool level_low = false;
    bool pressure_out_of_range = false;
    bool sensor_invalid = false;
    bool overtemp = false;

    bool any() const {
        return level_low || pressure_out_of_range || sensor_invalid || overtemp;
    }

    std::string to_string() const {
        std::string s;
        if (level_low) s += "[LEVEL_LOW] ";
        if (pressure_out_of_range) s += "[PRESSURE_OOR] ";
        if (sensor_invalid) s += "[SENSOR_INVALID] ";
        if (overtemp) s += "[OVERTEMP] ";
        if (s.empty()) s = "[NONE]";
        return s;
    }
};

struct CANMessage {
    uint32_t id = 0;
    double data = 0.0; // simple for the assignment demo
};