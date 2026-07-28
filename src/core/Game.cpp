#include "core/Game.hpp"
#include "core/CollisionHandler.hpp"
#include "utils/Constants.hpp"

#include <sstream>
#include <algorithm>
#include <iostream>

namespace
{
    [[nodiscard]] const char *getDifficultyLabel(const Constants::Difficulty difficulty) noexcept
    {
        switch (difficulty)
        {
        case Constants::Difficulty::Easy:
            return "Easy";
        case Constants::Difficulty::Medium:
            return "Medium";
        case Constants::Difficulty::Hard:
            return "Hard";
        }
        return "Easy";
    }
}

Game::Game()
    : m_window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), Constants::WINDOW_TITLE),
      m_gameView(sf::FloatRect({0.0f, 0.0f},
                               {static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)})),
      m_highscoreManager(Constants::Paths::HIGHSCORE_FILE),
      m_settingsManager(Constants::Paths::SETTINGS_FILE),
      m_soundManager(m_soundBufferManager)
{
    m_window.setFramerateLimit(Constants::FRAME_RATE_LIMIT);

    m_soundManager.setVolume(m_settingsManager.getVolume());
    m_soundManager.playMusic();

    // Background setup
    sf::Texture &bgTexture = m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::BACKGROUND);
    m_backgroundSprite = std::make_unique<sf::Sprite>(bgTexture);
    
    const sf::Vector2u bgSize = bgTexture.getSize();
    const float scaleX = static_cast<float>(Constants::WINDOW_WIDTH) / static_cast<float>(bgSize.x);
    const float scaleY = static_cast<float>(Constants::WINDOW_HEIGHT) / static_cast<float>(bgSize.y);
    const float bgScale = std::max(scaleX, scaleY);
    m_backgroundSprite->setScale({bgScale, bgScale});

    // Ensure default font cache warming
    [[maybe_unused]] sf::Font &font = m_fontManager.get(Constants::Paths::FONTS_DIR, Constants::Assets::FONT);

    // Main Menu Buttons
    m_startButton = std::make_unique<Button>(m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::START_BUTTON));
    m_startButton->setScale({Constants::BUTTON_SCALE, Constants::BUTTON_SCALE});
    m_startButton->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 420.0f});

    m_settingsButton = std::make_unique<Button>(m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::SETTINGS_BUTTON));
    m_settingsButton->setScale({Constants::BUTTON_SCALE, Constants::BUTTON_SCALE});
    m_settingsButton->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 500.0f});

    m_backButton = std::make_unique<Button>(m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::BACK_BUTTON));
    m_backButton->setScale({Constants::BUTTON_SCALE, Constants::BUTTON_SCALE});
    m_backButton->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 620.0f});

    // Game Over Buttons
    m_gameOverRestartButton = std::make_unique<Button>(m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::RESTART_BUTTON));
    m_gameOverRestartButton->setScale({Constants::BUTTON_SCALE, Constants::BUTTON_SCALE});
    m_gameOverRestartButton->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 400.0f});

    m_gameOverMenuButton = std::make_unique<Button>(m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::MENU_BUTTON));
    m_gameOverMenuButton->setScale({Constants::BUTTON_SCALE, Constants::BUTTON_SCALE});
    m_gameOverMenuButton->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 540.0f});

    // Difficulty Settings Buttons Setup
    constexpr float kDiffBtnWidth = 110.0f;
    constexpr float kDiffBtnHeight = 44.0f;
    constexpr float kDiffBtnY = 260.0f;
    constexpr float kDiffBtnStartX = 100.0f;
    constexpr float kDiffBtnGap = 130.0f;

    auto initializeDifficultyButton = [](sf::RectangleShape &button, const float centerX) {
        button.setSize({kDiffBtnWidth, kDiffBtnHeight});
        button.setOrigin({kDiffBtnWidth * 0.5f, kDiffBtnHeight * 0.5f});
        button.setPosition({centerX, kDiffBtnY});
        button.setFillColor(sf::Color(120, 120, 120));
        button.setOutlineThickness(2.0f);
        button.setOutlineColor(sf::Color::Black);
    };

    initializeDifficultyButton(m_easyButton, kDiffBtnStartX + 40.0f);
    initializeDifficultyButton(m_mediumButton, kDiffBtnStartX + 40.0f + kDiffBtnGap);
    initializeDifficultyButton(m_hardButton, kDiffBtnStartX + 40.0f + (kDiffBtnGap * 2.0f));

    m_volumeSlider = std::make_unique<VolumeSlider>(sf::Vector2f{90.0f, 180.0f}, 300.0f, m_settingsManager.getVolume());
}

void Game::run()
{
    while (m_window.isOpen())
    {
        const float deltaTime = m_clock.restart().asSeconds();
        pollEvents();
        updateState(deltaTime);
        renderFrame();
    }
}

void Game::pollEvents()
{
    while (const std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }

        if (m_state == GameState::Playing)
        {
            if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Left || keyPressed->code == sf::Keyboard::Key::A)
                {
                    m_player->moveLeft();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Right || keyPressed->code == sf::Keyboard::Key::D)
                {
                    m_player->moveRight();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Space)
                {
                    m_player->setShooting(true);
                }
            }
            else if (const auto *keyReleased = event->getIf<sf::Event::KeyReleased>())
            {
                if (keyReleased->code == sf::Keyboard::Key::Left || keyReleased->code == sf::Keyboard::Key::A ||
                    keyReleased->code == sf::Keyboard::Key::Right || keyReleased->code == sf::Keyboard::Key::D)
                {
                    m_player->stopHorizontal();
                }
                else if (keyReleased->code == sf::Keyboard::Key::Space)
                {
                    m_player->setShooting(false);
                }
            }
        }
        else if (m_state == GameState::Settings)
        {
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePressed->button == sf::Mouse::Button::Left)
                {
                    if (m_volumeSlider->isPointOnTrack(mousePressed->position))
                    {
                        m_isDraggingSlider = true;
                        processVolumeDrag(mousePressed->position);
                    }
                }
            }
            else if (const auto *mouseReleased = event->getIf<sf::Event::MouseButtonReleased>())
            {
                if (mouseReleased->button == sf::Mouse::Button::Left)
                {
                    m_isDraggingSlider = false;
                    processSettingsInput(mouseReleased->position);
                }
            }
            else if (const auto *mouseMoved = event->getIf<sf::Event::MouseMoved>())
            {
                if (m_isDraggingSlider)
                {
                    processVolumeDrag(mouseMoved->position);
                }
            }
        }
        else if (const auto *mouseReleased = event->getIf<sf::Event::MouseButtonReleased>())
        {
            if (mouseReleased->button == sf::Mouse::Button::Left)
            {
                if (m_state == GameState::Menu)
                {
                    processMenuInput(mouseReleased->position);
                }
                else if (m_state == GameState::GameOver)
                {
                    processGameOverInput(mouseReleased->position);
                }
            }
        }

        if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Enter)
            {
                if (m_state == GameState::Menu || m_state == GameState::GameOver)
                {
                    launchGameSession();
                }
            }
        }
    }
}

void Game::processMenuInput(const sf::Vector2i &mousePos)
{
    if (m_startButton->isHovered(mousePos))
    {
        launchGameSession();
    }
    else if (m_settingsButton->isHovered(mousePos))
    {
        navigateToSettings();
    }
}

void Game::processGameOverInput(const sf::Vector2i &mousePos)
{
    if (m_gameOverRestartButton->isHovered(mousePos))
    {
        launchGameSession();
    }
    else if (m_gameOverMenuButton->isHovered(mousePos))
    {
        navigateToMenu();
    }
}

void Game::processSettingsInput(const sf::Vector2i &mousePos)
{
    if (m_backButton->isHovered(mousePos))
    {
        m_settingsManager.setVolume(m_volumeSlider->getValue());
        navigateToMenu();
        return;
    }

    const sf::Vector2f clickPoint{static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)};
    if (m_easyButton.getGlobalBounds().contains(clickPoint))
    {
        m_settingsManager.setDifficulty(Constants::Difficulty::Easy);
    }
    else if (m_mediumButton.getGlobalBounds().contains(clickPoint))
    {
        m_settingsManager.setDifficulty(Constants::Difficulty::Medium);
    }
    else if (m_hardButton.getGlobalBounds().contains(clickPoint))
    {
        m_settingsManager.setDifficulty(Constants::Difficulty::Hard);
    }
}

void Game::processVolumeDrag(const sf::Vector2i &mousePos)
{
    m_volumeSlider->handleClickOrDrag(mousePos);
    m_soundManager.setVolume(m_volumeSlider->getValue());
    m_settingsManager.setVolume(m_volumeSlider->getValue());
}

void Game::updateState(const float deltaTime)
{
    switch (m_state)
    {
    case GameState::Menu:
        updateMenuState();
        break;
    case GameState::Settings:
        updateSettingsState();
        break;
    case GameState::Playing:
        updateGameplay(deltaTime);
        break;
    case GameState::GameOver:
        updateGameOverState();
        break;
    }
}

void Game::updateMenuState()
{
    m_soundManager.playMusic();
}

void Game::updateSettingsState()
{
    m_soundManager.playMusic();
}

void Game::updateGameplay(const float deltaTime)
{
    if (m_player->isBeingSucked())
    {
        m_player->update(deltaTime);
        if (m_player->isFullyShrunk())
        {
            m_isNewHighscore = m_highscoreManager.submitScore(m_settingsManager.getDifficulty(), m_score);
            m_soundManager.playLoseSound();
            m_state = GameState::GameOver;
        }
        return;
    }

    m_player->update(deltaTime);
    m_platformManager->update(deltaTime);

    const float currentViewTop = m_gameView.getCenter().y - (static_cast<float>(Constants::WINDOW_HEIGHT) * 0.5f);
    const float desiredViewTop = m_player->getPosition().y - (static_cast<float>(Constants::WINDOW_HEIGHT) * 0.30f);

    if (desiredViewTop < currentViewTop)
    {
        const float newCenterY = desiredViewTop + (static_cast<float>(Constants::WINDOW_HEIGHT) * 0.5f);
        m_gameView.setCenter({m_gameView.getCenter().x, newCenterY});
    }
    m_viewTop = m_gameView.getCenter().y - (static_cast<float>(Constants::WINDOW_HEIGHT) * 0.5f);

    bool firedThisFrame = false;
    m_shootingManager->handleFiring(m_player->isShooting(), m_player->getMuzzlePosition(), firedThisFrame);
    if (firedThisFrame)
    {
        m_soundManager.playShootSound();
    }

#ifndef NDEBUG
    if (m_player->isShooting())
    {
        std::cout << "[DEBUG] shooting=true, monsters=" << m_platformManager->getMonsters().size()
                  << ", bullets=" << m_shootingManager->getBullets().size()
                  << ", fired=" << firedThisFrame << std::endl;
    }
#endif

    m_shootingManager->update(deltaTime, m_viewTop, Constants::WINDOW_HEIGHT);

    CollisionHandler::processBulletCollisions(*m_shootingManager, *m_platformManager);
    const CollisionHandler::PlayerCollisionOutcome outcome = CollisionHandler::processPlayerCollisions(*m_player, *m_platformManager);

    if (outcome.hasLanded)
    {
        m_soundManager.playJumpSound();
    }

    if (outcome.isHoleTriggered)
    {
        m_deathReason = "Sucked into a Black Hole!";
        return;
    }

    if (outcome.isPlayerDead)
    {
        m_deathReason = outcome.killedByMonster ? "Killed by a Monster!" : "Collided with a Hazard!";
        m_isNewHighscore = m_highscoreManager.submitScore(m_settingsManager.getDifficulty(), m_score);
        m_soundManager.playLoseSound();
        m_state = GameState::GameOver;
        return;
    }

    const float startY = static_cast<float>(Constants::WINDOW_HEIGHT) * Constants::PLAYER_START_Y_RATIO;
    m_heightClimbedSinceStart = std::max(0.0f, startY - m_player->getMaxHeightReached());

    m_platformManager->refresh(m_viewTop, m_heightClimbedSinceStart);

    m_score = static_cast<int>(m_heightClimbedSinceStart * Constants::SCORE_PER_UNIT_HEIGHT);

    const float viewBottom = m_gameView.getCenter().y + (static_cast<float>(Constants::WINDOW_HEIGHT) * 0.5f);
    if (m_player->getPosition().y - (m_player->getBounds().size.y * 0.5f) > viewBottom)
    {
        m_deathReason = "Fell off the screen!";
        m_isNewHighscore = m_highscoreManager.submitScore(m_settingsManager.getDifficulty(), m_score);
        m_soundManager.playLoseSound();
        m_state = GameState::GameOver;
    }
}

void Game::updateGameOverState()
{
}

void Game::launchGameSession()
{
    m_soundManager.stopMusic();

    m_player = std::make_unique<Player>(
        m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::LEFT_DOODLE),
        m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::RIGHT_DOODLE),
        m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::SHOOTING_POSE),
        m_textureManager.get(Constants::Paths::ASSETS_DIR, Constants::Assets::NOSE));

    m_player->setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f,
                           static_cast<float>(Constants::WINDOW_HEIGHT) * Constants::PLAYER_START_Y_RATIO});

    const Constants::Difficulty difficulty = m_settingsManager.getDifficulty();
    m_platformManager = std::make_unique<PlatformManager>(m_textureManager, Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT, difficulty);
    m_shootingManager = std::make_unique<ShootingManager>(m_textureManager, difficulty);

    m_gameView.setCenter({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, static_cast<float>(Constants::WINDOW_HEIGHT) * 0.5f});
    m_viewTop = 0.0f;

    m_score = 0;
    m_isNewHighscore = false;
    m_deathReason = "Fell off the screen!";
    m_heightClimbedSinceStart = 0.0f;
    m_state = GameState::Playing;
}

void Game::navigateToMenu()
{
    m_player.reset();
    m_platformManager.reset();
    m_shootingManager.reset();
    m_state = GameState::Menu;
}

void Game::navigateToSettings()
{
    m_volumeSlider->setValue(m_settingsManager.getVolume());
    m_state = GameState::Settings;
}

void Game::renderFrame()
{
    m_window.clear(Constants::Colors::BACKGROUND_FALLBACK);

    switch (m_state)
    {
    case GameState::Menu:
        drawMenu();
        break;
    case GameState::Settings:
        drawSettings();
        break;
    case GameState::Playing:
        drawGameplay();
        break;
    case GameState::GameOver:
        drawGameOver();
        break;
    }

    m_window.display();
}

void Game::drawBackground()
{
    m_window.setView(m_window.getDefaultView());
    m_window.draw(*m_backgroundSprite);
}

void Game::drawMenu()
{
    drawBackground();

    sf::Font &font = m_fontManager.get(Constants::Paths::FONTS_DIR, Constants::Assets::FONT);

    sf::Text title(font, Constants::GAME_TITLE, 52);
    title.setFillColor(Constants::Colors::TEXT_PRIMARY);
    title.setStyle(sf::Text::Bold);
    const sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({titleBounds.position.x + (titleBounds.size.x * 0.5f),
                     titleBounds.position.y + (titleBounds.size.y * 0.5f)});
    title.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 180.0f});
    m_window.draw(title);

    const Constants::Difficulty currentDifficulty = m_settingsManager.getDifficulty();
    std::ostringstream oss;
    oss << "Best (" << getDifficultyLabel(currentDifficulty) << "): " << m_highscoreManager.getHighscore(currentDifficulty);

    sf::Text highscoreText(font, oss.str(), 24);
    highscoreText.setFillColor(Constants::Colors::TEXT_PRIMARY);
    const sf::FloatRect hsBounds = highscoreText.getLocalBounds();
    highscoreText.setOrigin({hsBounds.position.x + (hsBounds.size.x * 0.5f),
                             hsBounds.position.y + (hsBounds.size.y * 0.5f)});
    highscoreText.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 260.0f});
    m_window.draw(highscoreText);

    m_startButton->render(m_window);
    m_settingsButton->render(m_window);
}

void Game::drawSettings()
{
    drawBackground();

    sf::Font &font = m_fontManager.get(Constants::Paths::FONTS_DIR, Constants::Assets::FONT);

    sf::Text title(font, "Settings", 40);
    title.setFillColor(Constants::Colors::TEXT_PRIMARY);
    title.setStyle(sf::Text::Bold);
    const sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({titleBounds.position.x + (titleBounds.size.x * 0.5f), titleBounds.position.y + (titleBounds.size.y * 0.5f)});
    title.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 90.0f});
    m_window.draw(title);

    sf::Text volumeLabel(font, "Volume", 20);
    volumeLabel.setFillColor(Constants::Colors::TEXT_PRIMARY);
    volumeLabel.setPosition({90.0f, 145.0f});
    m_window.draw(volumeLabel);

    m_volumeSlider->render(m_window);

    sf::Text volValue(font, std::to_string(m_volumeSlider->getValue()), 18);
    volValue.setFillColor(Constants::Colors::TEXT_PRIMARY);
    volValue.setPosition({400.0f, 172.0f});
    m_window.draw(volValue);

    sf::Text difficultyLabelText(font, "Difficulty", 20);
    difficultyLabelText.setFillColor(Constants::Colors::TEXT_PRIMARY);
    difficultyLabelText.setPosition({90.0f, 235.0f});
    m_window.draw(difficultyLabelText);

    m_window.draw(m_easyButton);
    m_window.draw(m_mediumButton);
    m_window.draw(m_hardButton);

    const Constants::Difficulty current = m_settingsManager.getDifficulty();
    auto drawButtonText = [&](const sf::RectangleShape &button, const char *labelStr, const bool isSelected) {
        sf::Text label(font, labelStr, 18);
        label.setFillColor(isSelected ? sf::Color::Yellow : sf::Color::White);
        label.setStyle(sf::Text::Bold);

        const sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin({bounds.position.x + (bounds.size.x * 0.5f), bounds.position.y + (bounds.size.y * 0.5f)});

        const sf::FloatRect buttonBounds = button.getGlobalBounds();
        const sf::Vector2f center{buttonBounds.position.x + (buttonBounds.size.x * 0.5f),
                                  buttonBounds.position.y + (buttonBounds.size.y * 0.5f)};
        label.setPosition(center);
        m_window.draw(label);
    };

    drawButtonText(m_easyButton, "Easy", current == Constants::Difficulty::Easy);
    drawButtonText(m_mediumButton, "Medium", current == Constants::Difficulty::Medium);
    drawButtonText(m_hardButton, "Hard", current == Constants::Difficulty::Hard);

    m_backButton->render(m_window);
}

void Game::drawGameplay()
{
    drawBackground();

    m_window.setView(m_gameView);
    m_platformManager->render(m_window);
    m_shootingManager->render(m_window);
    m_player->render(m_window);

    m_window.setView(m_window.getDefaultView());
    sf::Font &font = m_fontManager.get(Constants::Paths::FONTS_DIR, Constants::Assets::FONT);

    sf::Text scoreText(font, "Score: " + std::to_string(m_score), 22);
    scoreText.setFillColor(Constants::Colors::TEXT_PRIMARY);
    scoreText.setStyle(sf::Text::Bold);
    scoreText.setPosition({10.0f, 10.0f});
    m_window.draw(scoreText);
}

void Game::drawGameOver()
{
    drawBackground();

    sf::Font &font = m_fontManager.get(Constants::Paths::FONTS_DIR, Constants::Assets::FONT);

    sf::Text title(font, "Game Over", 44);
    title.setFillColor(Constants::Colors::TEXT_GAME_OVER);
    title.setStyle(sf::Text::Bold);
    const sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({titleBounds.position.x + (titleBounds.size.x * 0.5f), titleBounds.position.y + (titleBounds.size.y * 0.5f)});
    title.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 200.0f});
    m_window.draw(title);

    const Constants::Difficulty difficulty = m_settingsManager.getDifficulty();
    std::ostringstream oss;
    oss << "Score: " << m_score << "   Best (" << getDifficultyLabel(difficulty) << "): " << m_highscoreManager.getHighscore(difficulty);
    if (m_isNewHighscore)
    {
        oss << " (NEW!)";
    }

    sf::Text scoreText(font, oss.str(), 20);
    scoreText.setFillColor(Constants::Colors::TEXT_PRIMARY);
    const sf::FloatRect scoreBounds = scoreText.getLocalBounds();
    scoreText.setOrigin({scoreBounds.position.x + (scoreBounds.size.x * 0.5f), scoreBounds.position.y + (scoreBounds.size.y * 0.5f)});
    scoreText.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 320.0f});
    m_window.draw(scoreText);

    sf::Text deathText(font, "Cause: " + m_deathReason, 18);
    deathText.setFillColor(Constants::Colors::TEXT_PRIMARY);
    const sf::FloatRect deathBounds = deathText.getLocalBounds();
    deathText.setOrigin({deathBounds.position.x + (deathBounds.size.x * 0.5f), deathBounds.position.y + (deathBounds.size.y * 0.5f)});
    deathText.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 360.0f});
    m_window.draw(deathText);

    m_gameOverRestartButton->render(m_window);
    m_gameOverMenuButton->render(m_window);
}