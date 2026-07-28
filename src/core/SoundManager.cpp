#include "core/SoundManager.hpp"

#include <algorithm>
#include <string>
#include <string_view>

SoundManager::SoundManager(ResourceManager<sf::SoundBuffer> &soundBuffers)
    : m_soundBuffers(soundBuffers),
      m_jumpSound(m_soundBuffers.get(Constants::Paths::SOUNDS_DIR, Constants::Assets::SOUND_JUMP)),
      m_loseSound(m_soundBuffers.get(Constants::Paths::SOUNDS_DIR, Constants::Assets::SOUND_LOSE)),
      m_shootSound(m_soundBuffers.get(Constants::Paths::SOUNDS_DIR, Constants::Assets::SOUND_SHOOT))
{
    std::string musicPath;
    musicPath.reserve(std::string_view(Constants::Paths::SOUNDS_DIR).size() +
                       std::string_view(Constants::Assets::MUSIC_MENU).size());
    musicPath.append(Constants::Paths::SOUNDS_DIR).append(Constants::Assets::MUSIC_MENU);

    if (m_music.openFromFile(musicPath))
    {
        m_music.setLooping(true);
    }

    setVolume(Constants::DEFAULT_VOLUME);
}

void SoundManager::setVolume(const int volume0to100) noexcept
{
    m_volume = std::clamp(volume0to100, 0, 100);
    const float floatVolume = static_cast<float>(m_volume);

    m_music.setVolume(floatVolume);
    m_jumpSound.setVolume(floatVolume);
    m_loseSound.setVolume(floatVolume);
    m_shootSound.setVolume(floatVolume);
}

int SoundManager::getVolume() const noexcept
{
    return m_volume;
}

void SoundManager::playMusic()
{
    if (m_music.getStatus() != sf::SoundSource::Status::Playing)
    {
        m_music.play();
    }
}

void SoundManager::stopMusic() noexcept
{
    m_music.stop();
}

void SoundManager::playJumpSound()
{
    m_jumpSound.play();
}

void SoundManager::playLoseSound()
{
    m_loseSound.play();
}

void SoundManager::playShootSound()
{
    m_shootSound.play();
}