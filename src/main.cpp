#include "cuckoo_clock/cuckoo_clock.hpp"
#include "cuckoo_clock/sfml_clock_renderer.hpp"

#include <iostream>

int main() {
    try {
        std::cout << "Starting the Cuckoo Clock. Close the window or press Esc to exit.\n";
        cuckoo::BasicClock<cuckoo::SfmlClockRenderer, cuckoo::SystemTimeSource> clock(
            cuckoo::SfmlClockRenderer{}, cuckoo::SystemTimeSource{});
        clock.run();
    } catch (const std::exception& error) {
        std::cerr << "Could not start the clock: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
