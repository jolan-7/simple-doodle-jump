#include "core/GameObject.hpp"

GameObject::GameObject(const sf::Texture &texture)
    : m_sprite(texture)
{
    const sf::FloatRect localBounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin({localBounds.size.x * 0.5f, localBounds.size.y * 0.5f});
}

void GameObject::render(sf::RenderWindow &window)
{
    window.draw(m_sprite);
}

sf::FloatRect GameObject::getBounds() const
{
    return m_sprite.getGlobalBounds();
}

void GameObject::setPosition(const sf::Vector2f &position)
{
    m_sprite.setPosition(position);
}

sf::Vector2f GameObject::getPosition() const
{
    return m_sprite.getPosition();
}