#include "utils/HighscoreManager.hpp"
#include <fstream>

HighscoreManager::HighscoreManager(const std::string &filePath)
    : m_filePath(filePath)
{
    load();
}

void HighscoreManager::load()
{
    std::ifstream in(m_filePath);
    if (in.is_open())
    {
        int e = 0, m = 0, h = 0;
        if (in >> e >> m >> h)
        {
            m_highscoreEasy = e;
            m_highscoreMedium = m;
            m_highscoreHard = h;
        }
    }
}

void HighscoreManager::save() const
{
    std::ofstream out(m_filePath, std::ios::trunc);
    if (out.is_open())
    {
        out << m_highscoreEasy << " " << m_highscoreMedium << " " << m_highscoreHard;
    }
}

int &HighscoreManager::scoreFor(Constants::Difficulty difficulty)
{
    switch (difficulty)
    {
    case Constants::Difficulty::Easy:
        return m_highscoreEasy;
    case Constants::Difficulty::Medium:
        return m_highscoreMedium;
    case Constants::Difficulty::Hard:
        return m_highscoreHard;
    }
    return m_highscoreEasy;
}

int HighscoreManager::getHighscore(Constants::Difficulty difficulty) const
{
    switch (difficulty)
    {
    case Constants::Difficulty::Easy:
        return m_highscoreEasy;
    case Constants::Difficulty::Medium:
        return m_highscoreMedium;
    case Constants::Difficulty::Hard:
        return m_highscoreHard;
    }
    return m_highscoreEasy;
}

bool HighscoreManager::submitScore(Constants::Difficulty difficulty, int score)
{
    int &current = scoreFor(difficulty);
    if (score > current)
    {
        current = score;
        save();
        return true;
    }
    return false;
}
