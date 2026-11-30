#pragma once

#include <SFML/Audio.hpp>

#include <memory>

namespace cuckoo {

class AudioEffects {
public:
    AudioEffects();
    AudioEffects(const AudioEffects&) = delete;
    AudioEffects& operator=(const AudioEffects&) = delete;
    AudioEffects(AudioEffects&&) noexcept = default;
    AudioEffects& operator=(AudioEffects&&) noexcept = default;

    void playTick();
    void playBirdCall();
    void playPendulumBell();
    void cycleOutputDevice();

private:
    // Heap ownership keeps each buffer at a stable address when the renderer moves.
    std::unique_ptr<sf::SoundBuffer> tickBuffer_;
    std::unique_ptr<sf::SoundBuffer> birdBuffer_;
    std::unique_ptr<sf::SoundBuffer> bellBuffer_;
    std::unique_ptr<sf::Sound> tickSound_;
    std::unique_ptr<sf::Sound> birdSound_;
    std::unique_ptr<sf::Sound> bellSound_;
};

} // namespace cuckoo
