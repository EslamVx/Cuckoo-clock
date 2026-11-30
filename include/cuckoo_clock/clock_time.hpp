#pragma once

#include <chrono>
#include <ctime>

namespace cuckoo {

struct ClockTime {
    int hour{0};
    int minute{0};
    int second{0};
    int dayOfYear{0};
    int year{0};
};

class TimeSource {
public:
    virtual ~TimeSource() = default;
    virtual ClockTime now() const = 0;
};

class SystemTimeSource final : public TimeSource {
public:
    ClockTime now() const override {
        const auto point = std::chrono::system_clock::now();
        const std::time_t raw = std::chrono::system_clock::to_time_t(point);
        std::tm local{};
#ifdef _WIN32
        localtime_s(&local, &raw);
#else
        localtime_r(&raw, &local);
#endif
        return {local.tm_hour, local.tm_min, local.tm_sec,
                local.tm_yday, local.tm_year + 1900};
    }
};

} // namespace cuckoo
