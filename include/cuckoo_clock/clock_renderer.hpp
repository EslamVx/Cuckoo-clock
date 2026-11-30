#pragma once

#include "cuckoo_clock/clock_hand.hpp"

namespace cuckoo {

struct ClockFrame {
    ClockTime time;
    double hourAngle{};
    double minuteAngle{};
    double secondAngle{};
    double pendulumAngle{};
    double birdProgress{}; // 0 hidden, 1 fully outside
    bool calling{};
    bool collision{};
    bool tickStarted{};
    bool birdCallStarted{};
    bool bellStarted{};
};

class ClockRenderer {
public:
    virtual ~ClockRenderer() = default;
    virtual bool isOpen() const = 0;
    virtual bool pollEvents() = 0;
    virtual void draw(const ClockFrame& frame) = 0;
};

} // namespace cuckoo
