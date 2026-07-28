#include "core/CollisionHandler.hpp"
#include "entities/platforms/NormalPlatform.hpp"
#include "entities/platforms/BreakablePlatform.hpp"
#include "utils/Constants.hpp"

#include <cmath>
#include <algorithm>
#include <vector>

namespace CollisionHandler
{
    namespace
    {
        // Modernized helper: Circle-to-AABB intersection check using std::clamp
        [[nodiscard]] bool hasCircleRectIntersection(const sf::Vector2f circleCenter, const float radius, const sf::FloatRect &rect) noexcept
        {
            const float closestX = std::clamp(circleCenter.x, rect.position.x, rect.position.x + rect.size.x);
            const float closestY = std::clamp(circleCenter.y, rect.position.y, rect.position.y + rect.size.y);
            const float deltaX = circleCenter.x - closestX;
            const float deltaY = circleCenter.y - closestY;

            return (deltaX * deltaX + deltaY * deltaY) <= (radius * radius);
        }

        // Priority 1: Holes check (highest priority, interrupts all other interactions)
        bool checkHoleInteractions(Player &player, PlatformManager &platformManager, PlayerCollisionOutcome &outcome)
        {
            const sf::FloatRect playerBounds = player.getBounds();
            const sf::Vector2f playerCenter{
                playerBounds.position.x + (playerBounds.size.x * 0.5f),
                playerBounds.position.y + (playerBounds.size.y * 0.5f)
            };
            const float playerRadius = std::max(playerBounds.size.x, playerBounds.size.y) * 0.5f;

            for (Hole *hole : platformManager.getHoles())
            {
                const float holeRadius = hole->getBounds().size.x * 0.5f;
                const sf::Vector2f holePosition = hole->getPosition();

                const bool intersectsRect = hasCircleRectIntersection(holePosition, holeRadius, playerBounds);
                const bool intersectsRadius = std::hypot(playerCenter.x - holePosition.x, playerCenter.y - holePosition.y) < (holeRadius + playerRadius);

                if (intersectsRect || intersectsRadius)
                {
                    player.startHoleSuck(holePosition);
                    outcome.isHoleTriggered = true;
                    return true;
                }
            }
            return false;
        }

        // Priority 2: Monster check (land on top to bounce, touch side/bottom to die)
        bool checkMonsterInteractions(Player &player, PlatformManager &platformManager, PlayerCollisionOutcome &outcome)
        {
            const sf::FloatRect playerBounds = player.getBounds();
            constexpr float kHitboxMargin = 6.0f;

            const float playerLeft = playerBounds.position.x + kHitboxMargin;
            const float playerRight = playerBounds.position.x + playerBounds.size.x - kHitboxMargin;

            for (Monster *monster : platformManager.getMonsters())
            {
                const sf::FloatRect monsterBounds = monster->getBounds();
                const float monsterLeft = monsterBounds.position.x + kHitboxMargin;
                const float monsterRight = monsterBounds.position.x + monsterBounds.size.x - kHitboxMargin;

                const bool hasHorizontalOverlap = (playerLeft < monsterRight) && (playerRight > monsterLeft);
                if (!hasHorizontalOverlap)
                {
                    continue;
                }

                const float previousBottom = player.getPreviousBottom();
                const float currentBottom = playerBounds.position.y + playerBounds.size.y;
                const float monsterTop = monsterBounds.position.y;

                const bool landedFromAbove = player.isFalling() &&
                                             (previousBottom <= monsterTop) &&
                                             (currentBottom >= monsterTop);

                if (landedFromAbove)
                {
                    player.setVerticalVelocity(Constants::MONSTER_BOUNCE_VELOCITY);
                    outcome.hasLanded = true;
                    return true;
                }

                const float playerTop = playerBounds.position.y + kHitboxMargin;
                const float playerBottom = playerBounds.position.y + playerBounds.size.y - kHitboxMargin;
                const float monsterTopMargin = monsterBounds.position.y + kHitboxMargin;
                const float monsterBottomMargin = monsterBounds.position.y + monsterBounds.size.y - kHitboxMargin;

                const bool hasVerticalOverlap = (playerTop < monsterBottomMargin) && (playerBottom > monsterTopMargin);
                if (hasVerticalOverlap)
                {
                    outcome.isPlayerDead = true;
                    outcome.killedByMonster = true;
                    return true;
                }
            }
            return false;
        }

        // Priority 3: Platform check (normal, breakable, spring)
        bool checkPlatformInteractions(Player &player, PlatformManager &platformManager, PlayerCollisionOutcome &outcome)
        {
            if (!player.isFalling())
            {
                return false;
            }

            const sf::FloatRect playerBounds = player.getBounds();
            const float playerLeft = playerBounds.position.x;
            const float playerRight = playerBounds.position.x + playerBounds.size.x;
            const float currentBottom = playerBounds.position.y + playerBounds.size.y;
            const float previousBottom = player.getPreviousBottom();

            for (Platform *platform : platformManager.getPlatforms())
            {
                if (!platform->isSolid())
                {
                    continue;
                }

                const sf::FloatRect platformBounds = platform->getBounds();
                const float platformTop = platformBounds.position.y;
                const float platformLeft = platformBounds.position.x;
                const float platformRight = platformBounds.position.x + platformBounds.size.x;

                const bool hasHorizontalOverlap = (playerRight >= platformLeft) && (playerLeft <= platformRight);
                if (!hasHorizontalOverlap)
                {
                    continue;
                }

                const bool crossedTopThisFrame = (previousBottom <= platformTop) && (currentBottom >= platformTop);
                if (!crossedTopThisFrame)
                {
                    continue;
                }

                // Handle breakable platforms
                if (auto *breakable = dynamic_cast<BreakablePlatform *>(platform))
                {
                    breakable->onPlayerLand();
                    player.enterDraggedState(Constants::BREAKABLE_FALL_SPEED);
                    return true;
                }

                player.leaveDraggedState();

                // Handle normal platforms and spring interactions
                float targetVelocity = 0.0f;
                if (auto *normal = dynamic_cast<NormalPlatform *>(platform);
                    normal != nullptr && normal->hasSpring() &&
                    playerBounds.findIntersection(normal->getSpringBounds()).has_value())
                {
                    targetVelocity = normal->onSpringLand();
                }
                else
                {
                    targetVelocity = platform->onPlayerLand();
                }

                player.setVerticalVelocity(targetVelocity);
                outcome.hasLanded = true;
                return true;
            }
            return false;
        }
    } // anonymous namespace

    PlayerCollisionOutcome processPlayerCollisions(Player &player, PlatformManager &platformManager)
    {
        PlayerCollisionOutcome outcome;

        if (player.isBeingSucked())
        {
            return outcome;
        }

        // Enforce Priority 1 -> 2 -> 3
        if (checkHoleInteractions(player, platformManager, outcome))
        {
            return outcome;
        }

        if (checkMonsterInteractions(player, platformManager, outcome))
        {
            return outcome;
        }

        checkPlatformInteractions(player, platformManager, outcome);

        return outcome;
    }

    void processBulletCollisions(ShootingManager &shootingManager, PlatformManager &platformManager)
    {
        const auto bulletSnapshot = shootingManager.getBullets();
        const auto monsterSnapshot = platformManager.getMonsters();

        for (Bullet *bullet : bulletSnapshot)
        {
            if (bullet->isExpired())
            {
                continue;
            }

            const sf::FloatRect bulletBounds = bullet->getBounds();

            for (Monster *monster : monsterSnapshot)
            {
                if (monster->isDead())
                {
                    continue;
                }

                if (bulletBounds.findIntersection(monster->getBounds()).has_value())
                {
                    monster->takeDamage();
                    shootingManager.removeBullet(bullet);
                    break; // Bullet is consumed upon hit
                }
            }
        }
    }
}