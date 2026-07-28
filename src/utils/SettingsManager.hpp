#pragma once
#include "utils/Constants.hpp"
#include <string>

// Loads and saves the volume level and selected difficulty to disk
// (settings.txt), so they persist across program runs.
class SettingsManager
{
public:
    explicit SettingsManager(const std::string &filePath);

    int getVolume() const;
    void setVolume(int volume0to100);

    Constants::Difficulty getDifficulty() const;
    void setDifficulty(Constants::Difficulty difficulty);

    void save() const;

private:
    void load();

    std::string m_filePath;
    int m_volume = Constants::DEFAULT_VOLUME;
    Constants::Difficulty m_difficulty = Constants::Difficulty::Easy;
};
