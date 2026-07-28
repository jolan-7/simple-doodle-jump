#include "entities/Hole.hpp"

Hole::Hole(const sf::Texture &texture)
    : GameObject(texture)
{
}

void Hole::update(float /*deltaTime*/)
{
    // Holes are static decorations; they don't move.
}
