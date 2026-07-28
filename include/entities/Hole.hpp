#pragma once
#include "core/GameObject.hpp"

// A stationary hazard (Hard difficulty only) that, on contact, takes
// priority over every other collision and freezes the entire world
// while the player is shrunk and pulled into its center. See
// Game::updatePlaying for how the priority/freeze is enforced.
class Hole : public GameObject
{
public:
    explicit Hole(const sf::Texture &texture);

    void update(float deltaTime) override; // no-op: holes are static
};
