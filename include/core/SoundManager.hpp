#pragma once

#include "core/ResourceManager.hpp"
#include "utils/Constants.hpp"

#include <SFML/Audio.hpp>

// Central manager for background music and sound effects (jump, lose, shoot).
// Propagates volume changes across all active audio streams and sound buffers.
class SoundManager
{
public:
    explicit SoundManager(ResourceManager<sf::SoundBuffer> &soundBuffers);
    ~SoundManager() = default;

    SoundManager(const SoundManager &) = delete;
    SoundManager &operator=(const SoundManager &) = delete;
    SoundManager(SoundManager &&) noexcept = delete;
    SoundManager &operator=(SoundManager &&) noexcept = delete;

    void setVolume(int volume0to100) noexcept;
    [[nodiscard]] int getVolume() const noexcept;

    void playMusic();
    void stopMusic() noexcept;

    void playJumpSound();
    void playLoseSound();
    void playShootSound();

private:
    ResourceManager<sf::SoundBuffer> &m_soundBuffers;
    sf::Music m_music;
    sf::Sound m_jumpSound;
    sf::Sound m_loseSound;
    sf::Sound m_shootSound;
    int m_volume = Constants::DEFAULT_VOLUME;
};