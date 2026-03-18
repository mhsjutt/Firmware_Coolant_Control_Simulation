#include <iostream>
#include <string>
#include <chrono>
#include <thread>

#include "can_bus.hpp"
#include "controller.hpp"
#include "io_sim.hpp"
#include "safety.hpp"
#include "state_machine.hpp"
#include "PID.hpp"
struct Args {
    double setpointC = 60.0;
    double fanOnC = 50.0;
    double fanOffC = 45.0;
    double pMin = 80.0;
    double pMax = 250.0;
    double hotMaxC = 75.0;
    double durationS = 20.0;
};

static Args parseArgs(int argc, char* argv[]) {
    Args a;
    for (int i = 1; i < argc; i++) {
        std::string k = argv[i];
        auto next = [&]() -> std::string {
            if (i + 1 >= argc) return "";
            return argv[++i];
        };

        if (k == "--setpointC") a.setpointC = std::stod(next());
        else if (k == "--fanOnC") a.fanOnC = std::stod(next());
        else if (k == "--fanOffC") a.fanOffC = std::stod(next());
        else if (k == "--pMin") a.pMin = std::stod(next());
        else if (k == "--pMax") a.pMax = std::stod(next());
        else if (k == "--hotMaxC") a.hotMaxC = std::stod(next());
        else if (k == "--durationS") a.durationS = std::stod(next());
    }
    return a;
}

static const char* stateName(SystemState s) {
    switch (s) {
        case SystemState::INIT: return "INIT";
        case SystemState::STANDBY: return "STANDBY";
        case SystemState::RUNNING: return "RUNNING";
        case SystemState::FAULT: return "FAULT";
        case SystemState::SHUTDOWN: return "SHUTDOWN";
        default: return "?";
    }
}

int main(int argc, char* argv[]) {
    const Args args = parseArgs(argc, argv);

    // Config
    SafetyLimits lim;
    lim.pressure_min_kpa = args.pMin;
    lim.pressure_max_kpa = args.pMax;
    lim.temp_hot_max_c = args.hotMaxC;

    ControlConfig cfg;
    cfg.temp_setpoint_c = args.setpointC;
    cfg.fan_on_c = args.fanOnC;
    cfg.fan_off_c = args.fanOffC;

    // Components
    CANBus can;
    IOSim io;



    io.setIgnition(true);
    io.setLevelOk(true);

    Controller ctrl;
    ctrl.setConfig(cfg);

    StateMachine sm;

    // Loop timing
    const double dt = 0.1;
    const int steps = static_cast<int>(args.durationS / dt);

    std::cout << "=== EAE Firmware Simulation ===\n";
    std::cout << "SetpointC=" << cfg.temp_setpoint_c
              << " FanOnC=" << cfg.fan_on_c
              << " FanOffC=" << cfg.fan_off_c
              << " Pressure=[" << lim.pressure_min_kpa << "," << lim.pressure_max_kpa << "]"
              << " HotTripC=" << lim.temp_hot_max_c
              << " DurationS=" << args.durationS << "\n\n";

    for (int k = 0; k < steps; k++) {
        // IO publishes CAN (e.g., inverter sends hot temp)
        io.publishCAN(can);

        // Receive CAN (optional in this demo; we just demonstrate receive)
        if (auto msg = can.receive(); msg.has_value()) {
            // In real firmware: decode based on ID.
            // Here: 0x100 is hot temp.
            if (msg->id == 0x100) {
                // overwrite hot temp from CAN to show the idea
                // (still also maintained by IOSim)
                // no-op: we already model it; but keeping hook for realism
            }
        }

        // Evaluate safety from sensor data
        const SensorData& s = io.sensors();
        FaultFlags faults = evaluateSafety(s, lim);

        // Update state machine
        sm.step(s.ignition, faults);

        // Compute outputs (if not running, controller will output safe states)
        ActuatorCmd cmd = ctrl.step(s, dt, faults);

        // In a real system, you might disable actuators unless RUNNING:
        if (sm.state() != SystemState::RUNNING) {
            cmd.pump_pwm_pct = 0.0;
            cmd.fan_on = (sm.state() == SystemState::FAULT); // keep fan on in fault
        }

        // Send commands over CAN (sim)
        can.send(CANMessage{0x200, cmd.pump_pwm_pct}); // pump duty
        can.send(CANMessage{0x201, cmd.fan_on ? 1.0 : 0.0}); // fan

        // Step the plant using outputs
        io.step(dt, cmd);

        // Console status (every 0.5s)
        if (k % 5 == 0) {
            std::cout
                << "t=" << (k * dt)
                << " state=" << stateName(sm.state())
                << " Thot=" << s.temp_hot_c
                << " Tcold=" << s.temp_cold_c
                << " PkPa=" << s.pressure_kpa
                << " level=" << (s.level_ok ? "OK" : "LOW")
                << " pump=" << cmd.pump_pwm_pct
                << "% fan=" << (cmd.fan_on ? "ON" : "OFF")
                << " faults=" << faults.to_string()
                << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::cout << "\nSimulation complete.\n";
    return 0;
}