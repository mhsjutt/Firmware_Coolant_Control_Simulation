#include "io_sim.hpp"
#include <algorithm>

// NOTE: These are intentionally "fake but reasonable" dynamics for interview demo.
// We simulate:
// - Heat generation that rises when ignition is ON
// - Pump increases heat removal from hot->cold
// - Fan increases cooling at radiator (cold side)
void IOSim::step(double dt_s, const ActuatorCmd& cmd) {
    time_s_ += dt_s;

    // Fake heat input (kinda like inverter/DC-DC load when ignition on)
    const double heat_in = sensors_.ignition ? 0.80 : 0.05; // degC per second equivalent

    // Pump effectiveness: transfers heat from hot to cold loop
    const double pump = std::clamp(cmd.pump_pwm_pct / 100.0, 0.0, 1.0);
    const double transfer = 0.90 * pump; // how strongly hot moves toward cold

    // Fan effectiveness: cools cold loop toward ambient
    const double ambient = 25.0;
    const double fan = cmd.fan_on ? 1.0 : 0.0;
    const double radiator = 0.60 * fan + 0.10; // some passive cooling always

    // Update hot temp: rises with heat_in, falls as it transfers to cold
    sensors_.temp_hot_c += (heat_in - transfer * (sensors_.temp_hot_c - sensors_.temp_cold_c)) * dt_s;

    // Update cold temp: rises as it receives heat from hot, falls toward ambient via radiator
    sensors_.temp_cold_c += (transfer * (sensors_.temp_hot_c - sensors_.temp_cold_c) - radiator * (sensors_.temp_cold_c - ambient)) * dt_s;

    // Fake pressure behavior: higher pump => higher pressure; fan doesn't matter
    sensors_.pressure_kpa = 110.0 + 70.0 * pump; // 110..180kPa typical in this demo
}

void IOSim::publishCAN(CANBus& bus) {
    // publish every 0.2s
    if (static_cast<int>(time_s_ * 10) % 2 == 0) {
        // Example: 0x100 = inverter/hot temp message
        bus.injectRx(CANMessage{0x100, sensors_.temp_hot_c});
    }
}