#pragma once

#include "cuckoo_clock/clock_hand.hpp"
#include "cuckoo_clock/clock_renderer.hpp"
#include "cuckoo_clock/cuckoo_bird.hpp"
#include "cuckoo_clock/clock_time.hpp"
#include "cuckoo_clock/pendulum.hpp"

#include <cmath>
#include <memory>
#include <utility>

namespace cuckoo {

template <typename Renderer, typename Source>
class BasicClock {
public:
    BasicClock(Renderer renderer, Source source)
        : renderer_(std::move(renderer)), source_(std::move(source)),
          hour_(75.f), minute_(105.f), second_(118.f) {}

    void run() {
        using Steady = std::chrono::steady_clock;
        auto previous = Steady::now();
        while (renderer_.isOpen()) {
            if (!renderer_.pollEvents()) break;
            const auto current = Steady::now();
            const double dt = std::chrono::duration<double>(current - previous).count();
            previous = current;
            update(dt);
            renderer_.draw(frame_);
        }
    }

private:
    void update(double dt) {
        elapsedSeconds_ += dt;
        frame_.tickStarted = false;
        frame_.birdCallStarted = false;
        frame_.bellStarted = false;
        frame_.time = source_.now();
        frame_.hourAngle = hour_.angleDegrees(frame_.time);
        frame_.minuteAngle = minute_.angleDegrees(frame_.time);
        frame_.secondAngle = second_.angleDegrees(frame_.time);

        if (lastSecond_ >= 0 && frame_.time.second != lastSecond_)
            frame_.tickStarted = true;
        lastSecond_ = frame_.time.second;

        if (frame_.time.minute == 0 && frame_.time.second <= 1 &&
            (lastHourEvent_ != frame_.time.dayOfYear * 24 + frame_.time.hour ||
             lastHourYear_ != frame_.time.year)) {
            bird_.trigger(2.2);
            collisionRemaining_ = 0.65;
            frame_.birdCallStarted = true;
            frame_.bellStarted = true;
            lastHourEvent_ = frame_.time.dayOfYear * 24 + frame_.time.hour;
            lastHourYear_ = frame_.time.year;
        }
        if (!startupBirdTriggered_ && elapsedSeconds_ >= 30.0) {
            bird_.trigger(5.0);
            startupBirdTriggered_ = true;
            frame_.birdCallStarted = true;
        }

        bird_.update(dt);
        collisionRemaining_ = (collisionRemaining_ > dt) ? collisionRemaining_ - dt : 0.0;
        frame_.birdProgress = bird_.progress();
        frame_.calling = bird_.calling();
        frame_.collision = collisionRemaining_ > 0.0;
        leftPendulum_.update(dt);
        rightPendulum_.update(dt);
        frame_.pendulumAngle = collisionRemaining_ > 0.0 ? 24.0 : leftPendulum_.angleDegrees();
    }

    Renderer renderer_;
    Source source_;
    HourHand hour_;
    MinuteHand minute_;
    SecondHand second_;
    CuckooBird bird_;
    Pendulum leftPendulum_{24.0, 2.2, 0.0};
    Pendulum rightPendulum_{24.0, 2.2, 0.0};
    ClockFrame frame_{};
    double collisionRemaining_{0.0};
    double elapsedSeconds_{0.0};
    bool startupBirdTriggered_{false};
    int lastHourEvent_{-1}, lastHourYear_{-1};
    int lastSecond_{-1};
};

} // namespace cuckoo
