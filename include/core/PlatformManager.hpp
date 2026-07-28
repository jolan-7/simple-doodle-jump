#pragma once

#include "entities/platforms/Platform.hpp"
#include "entities/Monster.hpp"
#include "entities/Hole.hpp"
#include "core/ResourceManager.hpp"
#include "core/SpawnSafety.hpp"
#include "utils/Constants.hpp"

#include <vector>
#include <memory>
#include <random>

// Owns and manages all live platform, monster, and hole instances.
// Guarantees path reachability by placing solid platforms within jump range
// while enforcing safety bounds across all entities.
class PlatformManager
{
public:
    PlatformManager(ResourceManager<sf::Texture> &textures, unsigned int windowWidth, unsigned int windowHeight,
                    Constants::Difficulty difficulty);
    ~PlatformManager();

    PlatformManager(const PlatformManager &) = delete;
    PlatformManager &operator=(const PlatformManager &) = delete;
    PlatformManager(PlatformManager &&) noexcept = delete;
    PlatformManager &operator=(PlatformManager &&) noexcept = delete;

    void update(float deltaTime);
    void render(sf::RenderWindow &window);

    // Cleans up off-screen/expired entities and generates fresh terrain above the camera view.
    void refresh(float viewTop, float playerHeightClimbed);

    [[nodiscard]] const std::vector<Platform *> &getPlatforms() const noexcept;
    [[nodiscard]] const std::vector<Monster *> &getMonsters() const noexcept;
    [[nodiscard]] const std::vector<Hole *> &getHoles() const noexcept;

    // Instantly removes and deletes a monster (e.g., killed by bullet).
    void removeMonster(Monster *monster);

private:
    [[nodiscard]] Platform *createSolidPlatform(float x, float y);
    [[nodiscard]] Platform *createBreakablePlatform(float x, float y);
    [[nodiscard]] Monster *createMonster(float x, float y);
    [[nodiscard]] Hole *createHole(float x, float y, bool isLarge);

    void spawnNextStep(float playerHeightClimbed);

    // Collects current bounding regions across platforms, monsters, and holes for collision checks.
    [[nodiscard]] std::vector<SpawnSafety::OccupiedRegion> collectOccupiedRegions() const;

private:
    std::vector<Platform *> m_platforms;
    std::vector<Monster *> m_monsters;
    std::vector<Hole *> m_holes;

    ResourceManager<sf::Texture> &m_textures;
    unsigned int m_windowWidth;
    unsigned int m_windowHeight;
    Constants::Difficulty m_difficulty;

    float m_lastSolidY = 0.0f;
    float m_lastSolidX = 0.0f;
    float m_startY = 0.0f;

    std::mt19937 m_rng{std::random_device{}()};
    std::bernoulli_distribution m_movingVsNormal;
    std::bernoulli_distribution m_breakableBonusRoll;
    std::bernoulli_distribution m_springDistribution;
    std::bernoulli_distribution m_monsterBonusRoll;
    std::bernoulli_distribution m_holeBonusRoll;
    std::bernoulli_distribution m_monsterTypeRoll;
    std::bernoulli_distribution m_holeSizeRoll;
};