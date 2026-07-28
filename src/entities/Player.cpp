#include "entities/Player.hpp"
#include "utils/Constants.hpp"

#include <algorithm>

Player::Player(const sf::Texture &leftTexture, const sf::Texture &rightTexture,
               const sf::Texture &shootingTexture, const sf::Texture &noseTexture)
    : GameObject(rightTexture),
      m_leftTexture(leftTexture),
      m_rightTexture(rightTexture),
      m_shootingTexture(shootingTexture),
      m_noseSprite(noseTexture)
{
    // Crop nose texture canvas to active region (26x26) and align top-center origin
    m_noseSprite.setTextureRect(sf::IntRect({0, 0}, {26, 26}));
    m_noseSprite.setOrigin({13.0f, 0.0f});
}

void Player::update(const float deltaTime)
{
    if (m_sucked)
    {
        updateHoleSuck(deltaTime);
        return;
    }

    const sf::FloatRect currentBounds = getBounds();
    m_previousBottom = currentBounds.position.y + currentBounds.size.y;

    m_velocity.x = m_horizontalInput * Constants::PLAYER_MOVE_SPEED;

    if (m_horizontalInput < 0.0f)
    {
        switchTexture(FacingDirection::Left);
    }
    else if (m_horizontalInput > 0.0f)
    {
        switchTexture(FacingDirection::Right);
    }

    if (!m_isDragged)
    {
        m_velocity.y += Constants::GRAVITY * deltaTime;
    }

    sf::Vector2f pos = getPosition();
    pos.x += m_velocity.x * deltaTime;
    pos.y += m_velocity.y * deltaTime;
    setPosition(pos);

    handleScreenWrap(Constants::WINDOW_WIDTH);

    const float currentY = getPosition().y;
    if (!m_maxHeightInitialized || currentY < m_maxHeightReached)
    {
        m_maxHeightReached = currentY;
        m_maxHeightInitialized = true;
    }

    if (m_shooting)
    {
        sf::Vector2f muzzle = getMuzzlePosition();
        muzzle.y -= Constants::NOSE_VERTICAL_OFFSET;
        m_noseSprite.setPosition(muzzle);
        m_noseSprite.setScale({m_facing == FacingDirection::Left ? -1.0f : 1.0f, 1.0f});
    }
}

void Player::render(sf::RenderWindow &window)
{
    window.draw(m_sprite);
    if (m_shooting)
    {
        window.draw(m_noseSprite);
    }
}

void Player::moveLeft() noexcept
{
    m_horizontalInput = -1.0f;
}

void Player::moveRight() noexcept
{
    m_horizontalInput = 1.0f;
}

void Player::stopHorizontal() noexcept
{
    m_horizontalInput = 0.0f;
}

void Player::setVerticalVelocity(const float velocityY) noexcept
{
    m_velocity.y = velocityY;
}

void Player::enterDraggedState(const float fallSpeed) noexcept
{
    m_isDragged = true;
    m_velocity.y = fallSpeed;
}

void Player::leaveDraggedState() noexcept
{
    m_isDragged = false;
}

bool Player::isBeingDragged() const noexcept
{
    return m_isDragged;
}

bool Player::isFalling() const noexcept
{
    return m_velocity.y > 0.0f;
}

float Player::getVerticalVelocity() const noexcept
{
    return m_velocity.y;
}

float Player::getPreviousBottom() const noexcept
{
    return m_previousBottom;
}

float Player::getMaxHeightReached() const noexcept
{
    return m_maxHeightReached;
}

void Player::setShooting(const bool isShooting)
{
    if (m_shooting == isShooting)
    {
        return;
    }

    m_shooting = isShooting;
    if (m_shooting)
    {
        applyTexture(m_shootingTexture, m_facing == FacingDirection::Left, Constants::SHOOTING_POSE_SCALE);
    }
    else
    {
        applyTexture(m_facing == FacingDirection::Left ? m_leftTexture : m_rightTexture, false, 1.0f);
    }
}

bool Player::isShooting() const noexcept
{
    return m_shooting;
}

sf::Vector2f Player::getMuzzlePosition() const noexcept
{
    const sf::FloatRect bounds = getBounds();
    const float muzzleX = bounds.position.x + (bounds.size.x * 0.5f);
    const float muzzleY = bounds.position.y;
    return {muzzleX, muzzleY};
}

void Player::startHoleSuck(const sf::Vector2f holeCenter)
{
    m_sucked = true;
    m_suckTarget = holeCenter;
    m_suckStartPosition = getPosition();
    m_suckElapsed = 0.0f;
}

void Player::updateHoleSuck(const float deltaTime)
{
    m_suckElapsed += deltaTime;
    const float t = std::min(1.0f, m_suckElapsed / Constants::HOLE_SUCK_DURATION);

    const sf::Vector2f newPos{
        m_suckStartPosition.x + (m_suckTarget.x - m_suckStartPosition.x) * t,
        m_suckStartPosition.y + (m_suckTarget.y - m_suckStartPosition.y) * t
    };
    setPosition(newPos);

    const float scale = std::max(0.0f, 1.0f - t);
    m_sprite.setScale({scale, scale});
}

bool Player::isBeingSucked() const noexcept
{
    return m_sucked;
}

bool Player::isFullyShrunk() const noexcept
{
    return m_sucked && (m_suckElapsed >= Constants::HOLE_SUCK_DURATION);
}

void Player::handleScreenWrap(const unsigned int windowWidth)
{
    sf::Vector2f pos = getPosition();
    const float halfWidth = getBounds().size.x * 0.5f;
    const float windowWidthF = static_cast<float>(windowWidth);

    if (pos.x + halfWidth < 0.0f)
    {
        pos.x = windowWidthF + halfWidth;
        setPosition(pos);
    }
    else if (pos.x - halfWidth > windowWidthF)
    {
        pos.x = -halfWidth;
        setPosition(pos);
    }
}

void Player::switchTexture(const FacingDirection direction)
{
    if (direction == m_facing)
    {
        return;
    }

    m_facing = direction;
    if (!m_shooting)
    {
        applyTexture(direction == FacingDirection::Left ? m_leftTexture : m_rightTexture, false, 1.0f);
    }
    else
    {
        applyTexture(m_shootingTexture, direction == FacingDirection::Left, Constants::SHOOTING_POSE_SCALE);
    }
}

void Player::applyTexture(const sf::Texture &texture, const bool flipHorizontally, const float scale)
{
    const sf::Vector2f oldPosition = getPosition();

    m_sprite.setTexture(texture, true);
    const sf::FloatRect localBounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin({localBounds.size.x * 0.5f, localBounds.size.y * 0.5f});
    m_sprite.setScale({(flipHorizontally ? -1.0f : 1.0f) * scale, scale});

    setPosition(oldPosition);
}