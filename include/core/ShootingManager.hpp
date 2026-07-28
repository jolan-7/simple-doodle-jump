#pragma once

#include "entities/Bullet.hpp"
#include "core/ResourceManager.hpp"
#include "utils/Constants.hpp"

#include <vector>

// Owns and updates all active Bullet instances.
// Handles firing cooldown based on difficulty settings and cleans up expired/off-screen bullets.
class ShootingManager
{
public:
    ShootingManager(ResourceManager<sf::Texture> &textures, Constants::Difficulty difficulty);
    ~ShootingManager();

    ShootingManager(const ShootingManager &) = delete;
    ShootingManager &operator=(const ShootingManager &) = delete;
    ShootingManager(ShootingManager &&) noexcept = delete;
    ShootingManager &operator=(ShootingManager &&) noexcept = delete;

    // Spawns a new bullet automatically when the fire cooldown allows it.
    void handleFiring(bool triggerHeld, sf::Vector2f muzzlePosition, bool &firedThisFrame);

    void update(float deltaTime, float viewTop, unsigned int windowHeight);
    void render(sf::RenderWindow &window);

    [[nodiscard]] const std::vector<Bullet *> &getBullets() const noexcept;

    // Removes and deletes a specific bullet instance immediately (e.g., on collision).
    void removeBullet(Bullet *bullet);

private:
    std::vector<Bullet *> m_bullets;
    ResourceManager<sf::Texture> &m_textures;
    float m_fireInterval = 0.0f;
    float m_cooldownRemaining = 0.0f;
};