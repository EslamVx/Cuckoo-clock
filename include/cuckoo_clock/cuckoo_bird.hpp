#pragma once

#include <memory>

namespace cuckoo {

class CuckooBird;

class BirdState {
public:
    virtual ~BirdState() = default;
    virtual void update(CuckooBird& bird, double deltaSeconds) = 0;
    virtual double progress() const = 0;
    virtual bool calling() const { return false; }
};

class CuckooBird {
public:
    CuckooBird();
    void trigger(double callDuration);
    void update(double deltaSeconds);
    double progress() const;
    bool calling() const;
    void setState(std::unique_ptr<BirdState> state);
    double remaining() const noexcept { return remaining_; }
    void setRemaining(double value) noexcept { remaining_ = value; }

private:
    std::unique_ptr<BirdState> state_;
    double remaining_{0.0};
};

} // namespace cuckoo
