#pragma once
#include "core/GameObject.hpp"

// A hazard that moves horizontally like a MovingPlatform, bounces off
// screen edges, and can be killed by bullets. Landing on top of it (from
// above, while falling) bounces the player like a platform; any other
// contact is instantly fatal. Deliberately its own GameObject (not a
// Platform subclass) since its rules (health, two-way collision with
// the player, death by bullets) don't fit the Platform contract at all.
class Monster : public GameObject
{
public:
    Monster(const sf::Texture &texture, unsigned int windowWidth, float speed, int health);

    void update(float deltaTime) override;

    // Applies one hit (from a bullet). Returns true if this hit killed it.
    bool takeDamage();

    bool isDead() const;

private:
    unsigned int m_windowWidth;
    float m_velocityX;
    int m_health;
};
