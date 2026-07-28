#include "entities/platforms/MovingPlatform.hpp"
#include "utils/Constants.hpp"

MovingPlatform::MovingPlatform(const sf::Texture &texture, unsigned int windowWidth, float speed)
    : Platform(texture),
      m_velocityX(speed),
      m_windowWidth(windowWidth)
{
}

void MovingPlatform::update(float deltaTime)
{
    sf::Vector2f pos = getPosition();
    float halfWidth = getBounds().size.x / 2.f;

    pos.x += m_velocityX * deltaTime;

    if (pos.x - halfWidth <= 0.f)
    {
        pos.x = halfWidth;
        m_velocityX = -m_velocityX;
    }
    else if (pos.x + halfWidth >= static_cast<float>(m_windowWidth))
    {
        pos.x = static_cast<float>(m_windowWidth) - halfWidth;
        m_velocityX = -m_velocityX;
    }

    setPosition(pos);
}

float MovingPlatform::onPlayerLand()
{
    return Constants::JUMP_VELOCITY;
}
