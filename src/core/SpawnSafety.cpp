#include "core/SpawnSafety.hpp"

#include <cmath>

namespace SpawnSafety
{
    bool overlapsAny(const sf::Vector2f candidateCenter,
                     const sf::Vector2f candidateHalfSize,
                     const std::span<const OccupiedRegion> existing,
                     const float padding) noexcept
    {
        for (const OccupiedRegion &region : existing)
        {
            const float dx = std::abs(candidateCenter.x - region.center.x);
            const float dy = std::abs(candidateCenter.y - region.center.y);

            const float combinedHalfWidth = candidateHalfSize.x + region.halfSize.x + padding;
            const float combinedHalfHeight = candidateHalfSize.y + region.halfSize.y + padding;

            if (dx < combinedHalfWidth && dy < combinedHalfHeight)
            {
                return true;
            }
        }

        return false;
    }
}