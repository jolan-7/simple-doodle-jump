#include "entities/platforms/Spring.hpp"
#include "utils/Constants.hpp"
#include <algorithm>

Spring::Spring(const sf::Texture &texture)
    : GameObject(texture)
{
}

void Spring::update(float deltaTime)
{
    if (m_compressTimer > 0.f)
    {
        m_compressTimer = std::max(0.f, m_compressTimer - deltaTime);
        float t = m_compressTimer / Constants::SPRING_COMPRESS_DURATION;
        float scaleY = Constants::SPRING_COMPRESSED_SCALE_Y + (1.f - Constants::SPRING_COMPRESSED_SCALE_Y) * (1.f - t);
        m_sprite.setScale({1.f, scaleY});
    }
    else
    {
        m_sprite.setScale({1.f, 1.f});
    }
}

void Spring::attachTo(sf::Vector2f platformPosition, sf::Vector2f platformSize)
{
    setPosition({platformPosition.x,
                  platformPosition.y - platformSize.y / 2.f - Constants::SPRING_HEIGHT / 2.f});
}

void Spring::compress()
{
    m_compressTimer = Constants::SPRING_COMPRESS_DURATION;
}
