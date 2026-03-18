#include <gtest/gtest.h>
#include "state_machine.hpp"

TEST(StateMachine, InitToStandbyWhenIgnitionOff) {
    StateMachine sm;
    FaultFlags f{};
    sm.step(false, f);
    EXPECT_EQ(sm.state(), SystemState::STANDBY);
}

TEST(StateMachine, RunningToFaultOnFaults) {
    StateMachine sm;
    FaultFlags ok{};
    sm.step(true, ok); // INIT -> RUNNING
    FaultFlags bad{};
    bad.level_low = true;
    sm.step(true, bad);
    EXPECT_EQ(sm.state(), SystemState::FAULT);
}