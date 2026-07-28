#include "entities/platforms/Platform.hpp"

Platform::Platform(const sf::Texture &texture)
    : GameObject(texture)
{
}

bool Platform::isSolid() const
{
    return m_solid;
}

bool Platform::isExpired() const
{
    return m_expired;
}
