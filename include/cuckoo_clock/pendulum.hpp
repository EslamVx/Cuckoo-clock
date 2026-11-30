#pragma once

#include <cmath>

namespace cuckoo {

class Pendulum {
public:
    Pendulum(double amplitudeDegrees = 24.0, double periodSeconds = 2.2,
             double phaseOffset = 0.0)
        : amplitude_(amplitudeDegrees), period_(periodSeconds), phase_(phaseOffset) {}

    void update(double deltaSeconds) { phase_ += deltaSeconds; }
    double angleDegrees() const {
        constexpr double tau = 6.28318530717958647692;
        return amplitude_ * std::sin((phase_ / period_) * tau);
    }

private:
    double amplitude_;
    double period_;
    double phase_;
};

} // namespace cuckoo
