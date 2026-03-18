#include "pid.hpp"
#include <algorithm>

PID::PID(double kp, double ki, double kd, double out_min, double out_max)
    : kp_(kp), ki_(ki), kd_(kd), out_min_(out_min), out_max_(out_max) {}

void PID::reset() {
    integral_ = 0.0;
    prev_error_ = 0.0;
    first_ = true;
}

void PID::setTunings(double kp, double ki, double kd) {
    kp_ = kp; ki_ = ki; kd_ = kd;
}

double PID::compute(double setpoint, double measured, double dt_s) {
    if (dt_s <= 0.0) return 0.0;

    const double error = setpoint - measured;

    // Integrator with basic anti-windup via output clamping feedback:
    integral_ += error * dt_s;

    double derivative = 0.0;
    if (!first_) derivative = (error - prev_error_) / dt_s;
    first_ = false;
    prev_error_ = error;

    double out = kp_ * error + ki_ * integral_ + kd_ * derivative;

    // Clamp output
    out = std::clamp(out, out_min_, out_max_);

    // Optional: clamp integral to reduce windup (simple)
    if (ki_ != 0.0) {
        const double i_max = (out_max_ / ki_);
        const double i_min = (out_min_ / ki_);
        integral_ = std::clamp(integral_, i_min, i_max);
    }

    return out;
}