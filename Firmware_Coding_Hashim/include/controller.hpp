#pragma once
#include "pid.hpp"
#include "system_types.hpp"
#include "safety.hpp"

struct ControlConfig {
    double temp_setpoint_c = 60.0; // CLI-settable
    double fan_on_c = 50.0;        // hysteresis
    double fan_off_c = 45.0;
};

class Controller {
public:
    Controller();

    ActuatorCmd step(const SensorData& s, double dt_s, const FaultFlags& faults);

    void setConfig(const ControlConfig& cfg) { cfg_ = cfg; }
    const ControlConfig& config() const { return cfg_; }

private:
    ControlConfig cfg_;
    PID pump_pid_;
    bool fan_on_ = false;
};