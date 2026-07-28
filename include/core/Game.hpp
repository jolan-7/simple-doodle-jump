#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "core/ResourceManager.hpp"
#include "core/PlatformManager.hpp"
#include "core/ShootingManager.hpp"
#include "core/SoundManager.hpp"
#include "entities/Player.hpp"
#include "states/GameState.hpp"
#include "utils/HighscoreManager.hpp"
#include "utils/SettingsManager.hpp"
#include "ui/Button.hpp"
#include "ui/VolumeSlider.hpp"

#include <memory>
#include <string>

// Manages main window lifecycle, state machine, and core game loop (poll -> update -> render).
class Game
{
public:
    Game();

    void run();

private:
    // Event handling & input processing
    void pollEvents();
    void processMenuInput(const sf::Vector2i &mousePos);
    void processGameOverInput(const sf::Vector2i &mousePos);
    void processSettingsInput(const sf::Vector2i &mousePos);
    void processVolumeDrag(const sf::Vector2i &mousePos);

    // State machine updates
    void updateState(float deltaTime);
    void updateMenuState();
    void updateSettingsState();
    void updateGameplay(float deltaTime);
    void updateGameOverState();

    // Scene rendering
    void renderFrame();
    void drawMenu();
    void drawSettings();
    void drawGameplay();
    void drawGameOver();
    void drawBackground();

    // State navigation transitions
    void launchGameSession();
    void navigateToMenu();
    void navigateToSettings();

private:
    sf::RenderWindow m_window;
    sf::View m_gameView;
    float m_viewTop = 0.0f;

    ResourceManager<sf::Texture> m_textureManager;
    ResourceManager<sf::Font> m_fontManager;
    ResourceManager<sf::SoundBuffer> m_soundBufferManager;
    HighscoreManager m_highscoreManager;
    SettingsManager m_settingsManager;
    SoundManager m_soundManager;

    GameState m_state = GameState::Menu;

    // Active gameplay entities & managers
    std::unique_ptr<Player> m_player;
    std::unique_ptr<PlatformManager> m_platformManager;
    std::unique_ptr<ShootingManager> m_shootingManager;
    std::unique_ptr<sf::Sprite> m_backgroundSprite;

    // UI Components
    std::unique_ptr<Button> m_startButton;
    std::unique_ptr<Button> m_settingsButton;
    std::unique_ptr<Button> m_backButton;
    std::unique_ptr<Button> m_gameOverRestartButton;
    std::unique_ptr<Button> m_gameOverMenuButton;

    sf::RectangleShape m_easyButton;
    sf::RectangleShape m_mediumButton;
    sf::RectangleShape m_hardButton;
    std::unique_ptr<VolumeSlider> m_volumeSlider;
    bool m_isDraggingSlider = false;

    // Gameplay metrics
    int m_score = 0;
    bool m_isNewHighscore = false;
    std::string m_deathReason = "Fell off the screen!";
    float m_heightClimbedSinceStart = 0.0f;

    sf::Clock m_clock;
};