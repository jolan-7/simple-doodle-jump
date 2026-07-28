#include "entities/Bullet.hpp"
#include "utils/Constants.hpp"

Bullet::Bullet(const sf::Texture &texture)
    : GameObject(texture)
{
}

void Bullet::update(const float deltaTime)
{
    const sf::Vector2f currentPos = getPosition();
    setPosition({currentPos.x, currentPos.y - (Constants::BULLET_SPEED * deltaTime)});
}

bool Bullet::isExpired() const noexcept
{
    return m_expired;
}

void Bullet::markExpired() noexcept
{
    m_expired = true;
}