#pragma once

#include <SFML/System/Vector2.hpp>

#include <span>
#include <vector>

// Shared collision and overlap check utilities to prevent entities (platforms,
// monsters, holes) from spawning on top of each other.
namespace SpawnSafety
{
    // A 2D bounding region represented by its center point and half-extents.
    struct OccupiedRegion
    {
        sf::Vector2f center{0.0f, 0.0f};
        sf::Vector2f halfSize{0.0f, 0.0f};
    };

    // Evaluates whether a proposed AABB (center + half-size) with optional extra padding
    // overlaps or touches any region within `existing`.
    [[nodiscard]] bool overlapsAny(sf::Vector2f candidateCenter,
                                   sf::Vector2f candidateHalfSize,
                                   std::span<const OccupiedRegion> existing,
                                   float padding = 0.0f) noexcept;
}