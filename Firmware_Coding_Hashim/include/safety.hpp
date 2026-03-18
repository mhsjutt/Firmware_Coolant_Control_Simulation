#pragma once
#include "system_types.hpp"

struct SafetyLimits {
    double temp_hot_max_c = 75.0;   // "avoid derating": control aims below setpoint; trip above this
    double temp_min_c = -40.0;      // sanity bounds
    double temp_max_c = 130.0;      // sanity bounds
    double pressure_min_kpa = 80.0; // fake range, tune as desired
    double pressure_max_kpa = 250.0;
};

FaultFlags evaluateSafety(const SensorData& s, const SafetyLimits& lim);