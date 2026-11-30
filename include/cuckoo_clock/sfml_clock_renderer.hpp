#pragma once

#include "cuckoo_clock/clock_renderer.hpp"

#include <SFML/Graphics.hpp>

namespace cuckoo {

class SfmlClockRenderer final : public ClockRenderer {
public:
    SfmlClockRenderer();
    bool isOpen() const override;
    bool pollEvents() override;
    void draw(const ClockFrame& frame) override;

private:
    void drawHand(sf::Vector2f center, double angleDegrees, float length,
                  float thickness, sf::Color color);
    sf::RenderWindow window_;
    sf::Font font_;
    bool hasFont_{false};
};

} // namespace cuckoo
