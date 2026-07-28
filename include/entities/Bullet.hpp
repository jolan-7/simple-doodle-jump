#pragma once

#include "core/GameObject.hpp"

// Projectile shot upward by the player to destroy monsters.
// Managed by ShootingManager and removed upon monster impact or leaving top of screen bounds.
class Bullet : public GameObject
{
public:
    explicit Bullet(const sf::Texture &texture);
    ~Bullet() override = default;

    Bullet(const Bullet &) = delete;
    Bullet &operator=(const Bullet &) = delete;
    Bullet(Bullet &&) noexcept = default;
    Bullet &operator=(Bullet &&) noexcept = default;

    void update(float deltaTime) override;

    [[nodiscard]] bool isExpired() const noexcept;
    void markExpired() noexcept;

private:
    bool m_expired = false;
};