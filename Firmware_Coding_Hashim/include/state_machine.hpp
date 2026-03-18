#pragma once
#include "system_types.hpp"

class StateMachine {
public:
    void step(bool ignition, const FaultFlags& faults);
    SystemState state() const { return state_; }

private:
    SystemState state_ = SystemState::INIT;
};