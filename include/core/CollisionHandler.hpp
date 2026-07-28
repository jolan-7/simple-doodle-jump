#pragma once

#include "entities/Player.hpp"
#include "core/PlatformManager.hpp"
#include "core/ShootingManager.hpp"

namespace CollisionHandler
{
    // Holds the outcome of the player's collision resolution for the current frame.
    struct PlayerCollisionOutcome
    {
        bool isHoleTriggered = false;
        bool isPlayerDead = false;
        bool killedByMonster = false;
        bool hasLanded = false;
    };

    // Evaluates player interactions with holes, monsters, and platforms in strict priority order.
    PlayerCollisionOutcome processPlayerCollisions(Player &player, PlatformManager &platformManager);

    // Evaluates interactions between active projectiles and monsters.
    void processBulletCollisions(ShootingManager &shootingManager, PlatformManager &platformManager);
}