#include "entities/platforms/NormalPlatform.hpp"
#include "utils/Constants.hpp"

NormalPlatform::NormalPlatform(const sf::Texture &texture, const sf::Texture *springTexture)
    : Platform(texture)
{
    if (springTexture != nullptr)
    {
        m_spring = std::make_unique<Spring>(*springTexture);
    }
}

void NormalPlatform::update(float deltaTime)
{
    if (m_spring)
    {
        m_spring->update(deltaTime);
        m_spring->attachTo(getPosition(), {Constants::PLATFORM_WIDTH, Constants::PLATFORM_HEIGHT});
    }
}

void NormalPlatform::render(sf::RenderWindow &window)
{
    GameObject::render(window);
    if (m_spring)
    {
        m_spring->render(window);
    }
}

float NormalPlatform::onPlayerLand()
{
    return Constants::JUMP_VELOCITY;
}

float NormalPlatform::onSpringLand()
{
    if (m_spring)
    {
        m_spring->compress();
    }
    return Constants::SPRING_JUMP_VELOCITY;
}

bool NormalPlatform::hasSpring() const
{
    return m_spring != nullptr;
}

sf::FloatRect NormalPlatform::getSpringBounds() const
{
    if (!m_spring)
    {
        return sf::FloatRect();
    }
    return m_spring->getBounds();
}
