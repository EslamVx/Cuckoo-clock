#include "cuckoo_clock/audio_effects.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace cuckoo {
namespace {
constexpr unsigned int sampleRate = 44100;
constexpr double pi = 3.14159265358979323846;

enum class Tone { Tick, Bird, Bell };

std::vector<std::int16_t> makeSamples(Tone tone) {
    double duration = 0.0;
    switch (tone) {
    case Tone::Tick: duration = 0.06; break;
    case Tone::Bird: duration = 0.48; break;
    case Tone::Bell: duration = 1.35; break;
    }

    const auto count = static_cast<std::size_t>(duration * sampleRate);
    std::vector<std::int16_t> samples(count);
    for (std::size_t i = 0; i < count; ++i) {
        const double t = static_cast<double>(i) / sampleRate;
        double value = 0.0;

        if (tone == Tone::Tick) {
            const double envelope = std::exp(-65.0 * t);
            value = envelope * (0.72 * std::sin(2.0 * pi * 1850.0 * t) +
                                0.28 * std::sin(2.0 * pi * 920.0 * t));
        } else if (tone == Tone::Bird) {
            const bool secondNote = t >= 0.22;
            const double noteTime = secondNote ? t - 0.22 : t;
            const double frequency = secondNote ? 720.0 : 930.0;
            const double noteDuration = secondNote ? 0.26 : 0.18;
            const double envelope = std::sin(pi * std::clamp(noteTime / noteDuration, 0.0, 1.0));
            value = 0.62 * envelope * std::sin(2.0 * pi * frequency * noteTime);
        } else {
            const double envelope = std::exp(-3.2 * t);
            value = envelope * (0.55 * std::sin(2.0 * pi * 880.0 * t) +
                                0.28 * std::sin(2.0 * pi * 1320.0 * t) +
                                0.17 * std::sin(2.0 * pi * 1760.0 * t));
        }

        constexpr double amplitude = 0.72 * 32767.0;
        samples[i] = static_cast<std::int16_t>(std::clamp(value * amplitude, -32767.0, 32767.0));
    }
    return samples;
}

sf::SoundBuffer makeBuffer(Tone tone) {
    const auto samples = makeSamples(tone);
    const std::vector<sf::SoundChannel> channels{sf::SoundChannel::Mono};
    return sf::SoundBuffer(samples.data(), samples.size(), 1, sampleRate, channels);
}
}

AudioEffects::AudioEffects()
    : tickBuffer_(std::make_unique<sf::SoundBuffer>(makeBuffer(Tone::Tick))),
      birdBuffer_(std::make_unique<sf::SoundBuffer>(makeBuffer(Tone::Bird))),
      bellBuffer_(std::make_unique<sf::SoundBuffer>(makeBuffer(Tone::Bell))),
      tickSound_(std::make_unique<sf::Sound>(*tickBuffer_)),
      birdSound_(std::make_unique<sf::Sound>(*birdBuffer_)),
      bellSound_(std::make_unique<sf::Sound>(*bellBuffer_)) {
    tickSound_->setVolume(58.f);
    birdSound_->setVolume(72.f);
    bellSound_->setVolume(78.f);
}

void AudioEffects::playTick() { tickSound_->play(); }
void AudioEffects::playBirdCall() { birdSound_->play(); }
void AudioEffects::playPendulumBell() { bellSound_->play(); }

void AudioEffects::cycleOutputDevice() {
    const auto devices = sf::PlaybackDevice::getAvailableDevices();
    if (devices.empty()) {
        std::cerr << "No audio output devices are available.\n";
        return;
    }

    const auto current = sf::PlaybackDevice::getDevice();
    const auto it = current ? std::find(devices.begin(), devices.end(), *current) : devices.end();
    const std::size_t currentIndex = it == devices.end()
        ? devices.size() - 1
        : static_cast<std::size_t>(std::distance(devices.begin(), it));
    const auto& nextDevice = devices[(currentIndex + 1) % devices.size()];
    if (sf::PlaybackDevice::setDevice(nextDevice)) {
        std::cout << "Audio output changed to: " << nextDevice << '\n';
        tickSound_->play();
    } else {
        std::cerr << "Could not switch audio output to: " << nextDevice << '\n';
    }
}

} // namespace cuckoo
