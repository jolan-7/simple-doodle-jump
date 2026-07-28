#include "entities/Monster.hpp"

Monster::Monster(const sf::Texture &texture, const unsigned int windowWidth, const float speed, const int health)
    : GameObject(texture),
      m_windowWidth(windowWidth),
      m_velocityX(speed),
      m_health(health)
{
}

void Monster::update(const float deltaTime)
{
    sf::Vector2f pos = getPosition();
    const float halfWidth = getBounds().size.x * 0.5f;
    const float windowWidthF = static_cast<float>(m_windowWidth);

    pos.x += m_velocityX * deltaTime;

    if (pos.x - halfWidth <= 0.0f)
    {
        pos.x = halfWidth;
        m_velocityX = -m_velocityX;
    }
    else if (pos.x + halfWidth >= windowWidthF)
    {
        pos.x = windowWidthF - halfWidth;
        m_velocityX = -m_velocityX;
    }

    setPosition(pos);
}

bool Monster::takeDamage() noexcept
{
    --m_health;
    return isDead();
}

bool Monster::isDead() const noexcept
{
    return m_health <= 0;
}