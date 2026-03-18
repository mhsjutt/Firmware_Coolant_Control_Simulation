#pragma once
#include "system_types.hpp"
#include "can_bus.hpp"

// Simple plant + IO emulation:
// - generates sensor values (2 temps + pressure + level + ignition)
// - updates a fake thermal response based on pump PWM and fan state
class IOSim {
public:
    void setIgnition(bool on) { sensors_.ignition = on; }
    void setLevelOk(bool ok) { sensors_.level_ok = ok; }

    // Step simulation by dt seconds using current actuator commands
    void step(double dt_s, const ActuatorCmd& cmd);

    // For CAN: publish "inverter temp" on CAN periodically
    void publishCAN(CANBus& bus);

    const SensorData& sensors() const { return sensors_; }

private:
    SensorData sensors_;
    double time_s_ = 0.0;
};