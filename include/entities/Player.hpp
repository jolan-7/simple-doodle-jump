#pragma once

#include "core/GameObject.hpp"

#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>

enum class FacingDirection
{
    Left,
    Right
};

// Player-controlled character handling physics, jumping, screen wrapping,
// altitude score tracking, shooting pose, and hazard interactions.
class Player : public GameObject
{
public:
    Player(const sf::Texture &leftTexture, const sf::Texture &rightTexture,
           const sf::Texture &shootingTexture, const sf::Texture &noseTexture);
    ~Player() override = default;

    Player(const Player &) = delete;
    Player &operator=(const Player &) = delete;
    Player(Player &&) noexcept = delete;
    Player &operator=(Player &&) noexcept = delete;

    void update(float deltaTime) override;
    void render(sf::RenderWindow &window) override;

    void moveLeft() noexcept;
    void moveRight() noexcept;
    void stopHorizontal() noexcept;

    void setVerticalVelocity(float velocityY) noexcept;

    void enterDraggedState(float fallSpeed) noexcept;
    void leaveDraggedState() noexcept;
    [[nodiscard]] bool isBeingDragged() const noexcept;

    [[nodiscard]] bool isFalling() const noexcept;
    [[nodiscard]] float getVerticalVelocity() const noexcept;
    [[nodiscard]] float getPreviousBottom() const noexcept;
    [[nodiscard]] float getMaxHeightReached() const noexcept;

    void setShooting(bool isShooting);
    [[nodiscard]] bool isShooting() const noexcept;

    [[nodiscard]] sf::Vector2f getMuzzlePosition() const noexcept;

    void startHoleSuck(sf::Vector2f holeCenter);
    void updateHoleSuck(float deltaTime);
    [[nodiscard]] bool isBeingSucked() const noexcept;
    [[nodiscard]] bool isFullyShrunk() const noexcept;

private:
    void handleScreenWrap(unsigned int windowWidth);
    void switchTexture(FacingDirection direction);
    void applyTexture(const sf::Texture &texture, bool flipHorizontally, float scale = 1.0f);

private:
    const sf::Texture &m_leftTexture;
    const sf::Texture &m_rightTexture;
    const sf::Texture &m_shootingTexture;

    FacingDirection m_facing = FacingDirection::Right;
    bool m_shooting = false;

    sf::Sprite m_noseSprite;

    sf::Vector2f m_velocity{0.0f, 0.0f};
    float m_horizontalInput = 0.0f;
    bool m_isDragged = false;

    float m_maxHeightReached = 0.0f;
    bool m_maxHeightInitialized = false;
    float m_previousBottom = 0.0f;

    bool m_sucked = false;
    sf::Vector2f m_suckTarget{0.0f, 0.0f};
    sf::Vector2f m_suckStartPosition{0.0f, 0.0f};
    float m_suckElapsed = 0.0f;
};