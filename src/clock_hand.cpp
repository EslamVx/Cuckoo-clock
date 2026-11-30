#include "cuckoo_clock/clock_hand.hpp"

#include <cmath>

namespace cuckoo {
namespace {
constexpr double pi = 3.14159265358979323846;
}

Point ClockHand::endpoint(Point center, const ClockTime& time) const {
    const double radians = angleDegrees(time) * pi / 180.0;
    return {center.x + length() * static_cast<float>(std::sin(radians)),
            center.y - length() * static_cast<float>(std::cos(radians))};
}

double HourHand::angleDegrees(const ClockTime& time) const {
    return (time.hour % 12) * 30.0 + time.minute * 0.5 + time.second / 120.0;
}

double MinuteHand::angleDegrees(const ClockTime& time) const {
    return time.minute * 6.0 + time.second * 0.1;
}

double SecondHand::angleDegrees(const ClockTime& time) const {
    return time.second * 6.0;
}

} // namespace cuckoo
