#include "controller.hpp"
#include <algorithm>

Controller::Controller()
    : pump_pid_(/*kp*/2.0, /*ki*/0.2, /*kd*/0.05, /*out_min*/0.0, /*out_max*/100.0) {}

ActuatorCmd Controller::step(const SensorData& s, double dt_s, const FaultFlags& faults) {
    ActuatorCmd cmd{};

    // Safety behavior
    if (faults.any()) {
        cmd.pump_pwm_pct = 0.0;
        cmd.fan_on = true; // conservative cooling attempt / visible state
        return cmd;
    }

    // If ignition off: stop pump and fan
    if (!s.ignition) {
        cmd.pump_pwm_pct = 0.0;
        cmd.fan_on = false;
        pump_pid_.reset();
        fan_on_ = false;
        return cmd;
    }

    // Pump: PID on hot temperature to maintain setpoint
    // If temp is below setpoint, PID will reduce output naturally.
    cmd.pump_pwm_pct = pump_pid_.compute(cfg_.temp_setpoint_c, s.temp_hot_c, dt_s);

    // Optional minimum pump speed for circulation when running
    cmd.pump_pwm_pct = std::max(cmd.pump_pwm_pct, 20.0);

    // Fan: ON/OFF with hysteresis using cold loop (radiator outlet) or hot loop
    // Here: use cold loop, because it reflects radiator performance.
    if (!fan_on_ && s.temp_cold_c >= cfg_.fan_on_c) fan_on_ = true;
    if (fan_on_ && s.temp_cold_c <= cfg_.fan_off_c) fan_on_ = false;

    // Also force fan ON if hot temp is getting high (extra safeguard)
    if (s.temp_hot_c >= (cfg_.temp_setpoint_c + 5.0)) fan_on_ = true;

    cmd.fan_on = fan_on_;
    return cmd;
}