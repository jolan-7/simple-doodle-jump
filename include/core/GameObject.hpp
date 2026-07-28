#pragma once

#include <SFML/Graphics.hpp>

// Abstract base class for all dynamic game world entities (Player, Platforms, Monsters, Bullets).
// Provides standardized interface for transformation, collision bounds, and frame lifecycles.
class GameObject
{
public:
    explicit GameObject(const sf::Texture &texture);
    virtual ~GameObject() = default;

    virtual void update(float deltaTime) = 0;
    virtual void render(sf::RenderWindow &window);

    [[nodiscard]] virtual sf::FloatRect getBounds() const;

    void setPosition(const sf::Vector2f &position);
    [[nodiscard]] sf::Vector2f getPosition() const;

protected:
    sf::Sprite m_sprite;
};