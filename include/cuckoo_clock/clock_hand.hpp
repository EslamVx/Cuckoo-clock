#pragma once

#include "cuckoo_clock/clock_time.hpp"

namespace cuckoo {

struct Point {
    float x{};
    float y{};
};

class ClockHand {
public:
    explicit ClockHand(float length) : length_(length) {}
    virtual ~ClockHand() = default;
    virtual double angleDegrees(const ClockTime& time) const = 0;
    float length() const noexcept { return length_; }
    Point endpoint(Point center, const ClockTime& time) const;

private:
    float length_;
};

class HourHand final : public ClockHand {
public:
    using ClockHand::ClockHand;
    double angleDegrees(const ClockTime& time) const override;
};

class MinuteHand final : public ClockHand {
public:
    using ClockHand::ClockHand;
    double angleDegrees(const ClockTime& time) const override;
};

class SecondHand final : public ClockHand {
public:
    using ClockHand::ClockHand;
    double angleDegrees(const ClockTime& time) const override;
};

} // namespace cuckoo
