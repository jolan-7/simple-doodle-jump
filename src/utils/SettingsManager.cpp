#include "utils/SettingsManager.hpp"
#include <fstream>

SettingsManager::SettingsManager(const std::string &filePath)
    : m_filePath(filePath)
{
    load();
}

void SettingsManager::load()
{
    std::ifstream in(m_filePath);
    if (in.is_open())
    {
        int savedVolume = m_volume;
        int savedDifficulty = static_cast<int>(m_difficulty);
        if (in >> savedVolume >> savedDifficulty)
        {
            m_volume = savedVolume;
            if (savedDifficulty >= 0 && savedDifficulty <= 2)
            {
                m_difficulty = static_cast<Constants::Difficulty>(savedDifficulty);
            }
        }
    }
}

void SettingsManager::save() const
{
    std::ofstream out(m_filePath, std::ios::trunc);
    if (out.is_open())
    {
        out << m_volume << " " << static_cast<int>(m_difficulty);
    }
}

int SettingsManager::getVolume() const
{
    return m_volume;
}

void SettingsManager::setVolume(int volume0to100)
{
    m_volume = volume0to100;
    save();
}

Constants::Difficulty SettingsManager::getDifficulty() const
{
    return m_difficulty;
}

void SettingsManager::setDifficulty(Constants::Difficulty newDifficulty)
{
    m_difficulty = newDifficulty;
    save();
}
