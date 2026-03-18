#include "state_machine.hpp"

void StateMachine::step(bool ignition, const FaultFlags& faults) {
    switch (state_) {
        case SystemState::INIT:
            state_ = ignition ? SystemState::RUNNING : SystemState::STANDBY;
            break;

        case SystemState::STANDBY:
            if (ignition) state_ = SystemState::RUNNING;
            break;

        case SystemState::RUNNING:
            if (faults.any()) {
                state_ = SystemState::FAULT;
            } else if (!ignition) {
                state_ = SystemState::SHUTDOWN;
            }
            break;

        case SystemState::FAULT:
            // Simple reset rule: ignition off clears to STANDBY (typical mobile behavior)
            if (!ignition && !faults.any()) {
                state_ = SystemState::STANDBY;
            }
            break;

        case SystemState::SHUTDOWN:
            // After shutdown, go back to STANDBY
            state_ = SystemState::STANDBY;
            break;
    }
}