#include "cuckoo_clock/cuckoo_bird.hpp"

#include <algorithm>

namespace cuckoo {
namespace {

class HiddenState final : public BirdState {
public:
    void update(CuckooBird&, double) override {}
    double progress() const override { return 0.0; }
};

class ReturningState final : public BirdState {
public:
    explicit ReturningState(double startingProgress) : start_(startingProgress) {}
    void update(CuckooBird& bird, double dt) override {
        elapsed_ += dt;
        if (elapsed_ >= duration) bird.setState(std::make_unique<HiddenState>());
    }
    double progress() const override { return start_ * (1.0 - std::min(1.0, elapsed_ / duration)); }
private:
    static constexpr double duration = 0.4;
    double start_;
    double elapsed_{0.0};
};

class CallingState final : public BirdState {
public:
    void update(CuckooBird& bird, double dt) override {
        const double next = bird.remaining() - dt;
        bird.setRemaining(next);
        if (next <= 0.0) bird.setState(std::make_unique<ReturningState>(1.0));
    }
    double progress() const override { return 1.0; }
    bool calling() const override { return true; }
};

class EmergingState final : public BirdState {
public:
    void update(CuckooBird& bird, double dt) override {
        elapsed_ += dt;
        if (elapsed_ >= duration) bird.setState(std::make_unique<CallingState>());
    }
    double progress() const override { return std::min(1.0, elapsed_ / duration); }
private:
    static constexpr double duration = 0.35;
    double elapsed_{0.0};
};

}

CuckooBird::CuckooBird() : state_(std::make_unique<HiddenState>()) {}

void CuckooBird::trigger(double callDuration) {
    remaining_ = callDuration;
    state_ = std::make_unique<EmergingState>();
}

void CuckooBird::update(double deltaSeconds) {
    if (state_) state_->update(*this, deltaSeconds);
}

double CuckooBird::progress() const { return state_ ? state_->progress() : 0.0; }
bool CuckooBird::calling() const { return state_ && state_->calling(); }

void CuckooBird::setState(std::unique_ptr<BirdState> state) { state_ = std::move(state); }

} // namespace cuckoo
