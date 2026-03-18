#include "safety.hpp"
#include <cmath>

static bool invalid_temp(double t, const SafetyLimits& lim) {
    return std::isnan(t) || t < lim.temp_min_c || t > lim.temp_max_c;
}

FaultFlags evaluateSafety(const SensorData& s, const SafetyLimits& lim) {
    FaultFlags f;

    if (!s.level_ok) {
        f.level_low = true;
    }

    if (std::isnan(s.pressure_kpa) || s.pressure_kpa < lim.pressure_min_kpa || s.pressure_kpa > lim.pressure_max_kpa) {
        f.pressure_out_of_range = true;
    }

    if (invalid_temp(s.temp_hot_c, lim) || invalid_temp(s.temp_cold_c, lim)) {
        f.sensor_invalid = true;
    }

    // Overtemp trip (protect inverter/DC-DC from derating / damage)
    if (s.temp_hot_c > lim.temp_hot_max_c) {
        f.overtemp = true;
    }

    return f;
}