#pragma once
#include "entities/platforms/Platform.hpp"

// Breaks on first contact: stops supporting the player and starts
// falling. Per spec, landing on it does NOT bounce the player -- the
// player is dragged down together with it (handled by CollisionHandler
// and Player's dragged state) unless they escape onto a neighboring
// solid platform.
class BreakablePlatform : public Platform
{
public:
    explicit BreakablePlatform(const sf::Texture &texture);

    void update(float deltaTime) override;
    float onPlayerLand() override;

    bool isBroken() const;

private:
    bool m_broken = false;
    float m_distanceFallen = 0.f;
};
