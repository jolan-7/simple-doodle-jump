#include "ui/Button.hpp"

Button::Button(const sf::Texture &texture)
    : m_sprite(texture)
{
    sf::FloatRect spriteBounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin({spriteBounds.size.x / 2.f, spriteBounds.size.y / 2.f});
}

void Button::setPosition(sf::Vector2f position)
{
    m_sprite.setPosition(position);
}

void Button::setScale(sf::Vector2f scale)
{
    m_sprite.setScale(scale);
}

void Button::render(sf::RenderWindow &window)
{
    window.draw(m_sprite);
}

bool Button::isHovered(sf::Vector2i point) const
{
    return m_sprite.getGlobalBounds().contains({static_cast<float>(point.x), static_cast<float>(point.y)});
}

sf::FloatRect Button::getBounds() const
{
    return m_sprite.getGlobalBounds();
}
