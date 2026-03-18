#include <gtest/gtest.h>
#include "safety.hpp"

TEST(Safety, LevelLowTrips) {
    SafetyLimits lim;
    SensorData s;
    s.level_ok = false;
    auto f = evaluateSafety(s, lim);
    EXPECT_TRUE(f.level_low);
    EXPECT_TRUE(f.any());
}

TEST(Safety, PressureOutOfRangeTrips) {
    SafetyLimits lim;
    SensorData s;
    s.pressure_kpa = 10.0;
    auto f = evaluateSafety(s, lim);
    EXPECT_TRUE(f.pressure_out_of_range);
}