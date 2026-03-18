#pragma once

class PID {
public:
    PID(double kp, double ki, double kd, double out_min, double out_max);

    // Returns control output, clamped to [out_min, out_max]
    double compute(double setpoint, double measured, double dt_s);

    // Optional helpers
    void reset();
    void setTunings(double kp, double ki, double kd);

private:
    double kp_;
    double ki_;
    double kd_;
    double out_min_;
    double out_max_;

    double integral_ = 0.0;
    double prev_error_ = 0.0;
    bool first_ = true;
};