#include "entities/platforms/BreakablePlatform.hpp"
#include "utils/Constants.hpp"

BreakablePlatform::BreakablePlatform(const sf::Texture &texture)
    : Platform(texture)
{
}

void BreakablePlatform::update(float deltaTime)
{
    if (m_broken)
    {
        float fallStep = Constants::BREAKABLE_FALL_SPEED * deltaTime;
        sf::Vector2f pos = getPosition();
        pos.y += fallStep;
        setPosition(pos);

        m_distanceFallen += fallStep;
        if (m_distanceFallen > static_cast<float>(Constants::WINDOW_HEIGHT))
        {
            m_expired = true;
        }
    }
}

float BreakablePlatform::onPlayerLand()
{
    m_broken = true;
    m_solid = false;
    // Per spec: no bounce. The player is dragged down with the falling
    // platform (see CollisionHandler / Player::enterDraggedState).
    return Constants::BREAKABLE_FALL_SPEED;
}

bool BreakablePlatform::isBroken() const
{
    return m_broken;
}
