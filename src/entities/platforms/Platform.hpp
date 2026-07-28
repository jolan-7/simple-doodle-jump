#pragma once
#include "core/GameObject.hpp"

// Base class for all platform types (Normal, Moving, Breakable).
// The rest of the game only ever touches platforms through Platform*,
// so landing behaviour dispatches virtually -- no per-type branching
// anywhere else in the codebase.
class Platform : public GameObject
{
public:
    explicit Platform(const sf::Texture &texture);
    virtual ~Platform() = default;

    // Called by the collision system when the player lands on top of
    // this platform while moving downward. Returns the vertical
    // velocity the player should be given immediately after landing.
    virtual float onPlayerLand() = 0;

    virtual bool isSolid() const;
    virtual bool isExpired() const;

protected:
    bool m_solid = true;
    bool m_expired = false;
};
