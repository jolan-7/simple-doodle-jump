#pragma once
#include "utils/Constants.hpp"
#include <string>

// Persists three independent high scores (one per difficulty), since
// different difficulties offer very different experiences and a direct
// score comparison across them wouldn't be fair (spec 7.2).
class HighscoreManager
{
public:
    explicit HighscoreManager(const std::string &filePath);

    int getHighscore(Constants::Difficulty difficulty) const;

    // Updates and persists the highscore for the given difficulty if
    // `score` beats the current one. Returns true if a new record was set.
    bool submitScore(Constants::Difficulty difficulty, int score);

private:
    void load();
    void save() const;
    int &scoreFor(Constants::Difficulty difficulty);
    int scoreForConst(Constants::Difficulty difficulty) const;

    std::string m_filePath;
    int m_highscoreEasy = 0;
    int m_highscoreMedium = 0;
    int m_highscoreHard = 0;
};
