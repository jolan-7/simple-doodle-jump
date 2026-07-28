#include "core/PlatformManager.hpp"
#include "core/SpawnSafety.hpp"
#include "entities/platforms/NormalPlatform.hpp"
#include "entities/platforms/MovingPlatform.hpp"
#include "entities/platforms/BreakablePlatform.hpp"

#include <cmath>
#include <algorithm>

namespace
{
    [[nodiscard]] float getMovingPlatformSpeed(const Constants::Difficulty difficulty) noexcept
    {
        switch (difficulty)
        {
        case Constants::Difficulty::Easy:
            return Constants::MOVING_PLATFORM_SPEED;
        case Constants::Difficulty::Medium:
        case Constants::Difficulty::Hard:
            return Constants::MOVING_PLATFORM_SPEED * 1.6f;
        }
        return Constants::MOVING_PLATFORM_SPEED;
    }

    [[nodiscard]] int getMonsterHealth(const Constants::Difficulty difficulty) noexcept
    {
        switch (difficulty)
        {
        case Constants::Difficulty::Easy:
            return Constants::MONSTER_HEALTH_EASY;
        case Constants::Difficulty::Medium:
            return Constants::MONSTER_HEALTH_MEDIUM;
        case Constants::Difficulty::Hard:
            return Constants::MONSTER_HEALTH_HARD;
        }
        return Constants::MONSTER_HEALTH_EASY;
    }
}

PlatformManager::PlatformManager(ResourceManager<sf::Texture> &textures, const unsigned int windowWidth,
                                 const unsigned int windowHeight, const Constants::Difficulty difficulty)
    : m_textures(textures),
      m_windowWidth(windowWidth),
      m_windowHeight(windowHeight),
      m_difficulty(difficulty),
      m_movingVsNormal(Constants::MOVING_PLATFORM_CHANCE),
      m_breakableBonusRoll(Constants::BREAKABLE_BONUS_CHANCE),
      m_springDistribution(Constants::SPRING_SPAWN_CHANCE),
      m_monsterBonusRoll(Constants::MONSTER_SPAWN_CHANCE),
      m_holeBonusRoll(Constants::HOLE_SPAWN_CHANCE),
      m_monsterTypeRoll(0.5),
      m_holeSizeRoll(0.5)
{
    const float startX = static_cast<float>(m_windowWidth) * 0.5f;
    m_startY = (static_cast<float>(m_windowHeight) * Constants::PLAYER_START_Y_RATIO) + Constants::PLAYER_HEIGHT;

    auto *firstPlatform = new NormalPlatform(
        m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::NORMAL_PLATFORM));
    firstPlatform->setPosition({startX, m_startY});
    m_platforms.push_back(firstPlatform);

    m_lastSolidY = m_startY;
    m_lastSolidX = startX;

    for (int i = 0; i < Constants::INITIAL_BAND_COUNT; ++i)
    {
        spawnNextStep(0.0f);
    }
}

PlatformManager::~PlatformManager()
{
    for (const Platform *platform : m_platforms)
    {
        delete platform;
    }
    for (const Monster *monster : m_monsters)
    {
        delete monster;
    }
    for (const Hole *hole : m_holes)
    {
        delete hole;
    }
}

Platform *PlatformManager::createSolidPlatform(const float x, const float y)
{
    Platform *platform = nullptr;
    if (m_movingVsNormal(m_rng))
    {
        platform = new MovingPlatform(
            m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::MOVING_PLATFORM),
            m_windowWidth, getMovingPlatformSpeed(m_difficulty));
    }
    else
    {
        const bool withSpring = m_springDistribution(m_rng);
        const sf::Texture *springTex = withSpring
            ? &m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::SPRING_SPRITE)
            : nullptr;

        platform = new NormalPlatform(
            m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::NORMAL_PLATFORM),
            springTex);
    }

    platform->setPosition({x, y});
    return platform;
}

Platform *PlatformManager::createBreakablePlatform(const float x, const float y)
{
    auto *platform = new BreakablePlatform(
        m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::BROKEN_PLATFORM));
    platform->setPosition({x, y});
    return platform;
}

Monster *PlatformManager::createMonster(const float x, const float y)
{
    const char *textureName = m_monsterTypeRoll(m_rng) ? Constants::Assets::MONSTER_BLUE : Constants::Assets::MONSTER_GREEN;
    auto *monster = new Monster(
        m_textures.get(Constants::Paths::ASSETS_DIR, textureName),
        m_windowWidth,
        Constants::MONSTER_MOVE_SPEED,
        getMonsterHealth(m_difficulty));

    monster->setPosition({x, y});
    return monster;
}

Hole *PlatformManager::createHole(const float x, const float y, const bool isLarge)
{
    const char *textureName = isLarge ? Constants::Assets::HOLE_LARGE : Constants::Assets::HOLE_SMALL;
    auto *hole = new Hole(m_textures.get(Constants::Paths::ASSETS_DIR, textureName));
    hole->setPosition({x, y});
    return hole;
}

std::vector<SpawnSafety::OccupiedRegion> PlatformManager::collectOccupiedRegions() const
{
    std::vector<SpawnSafety::OccupiedRegion> regions;
    regions.reserve(m_platforms.size() + m_monsters.size() + m_holes.size());

    auto addRegion = [&regions](const GameObject *entity) {
        const sf::FloatRect bounds = entity->getBounds();
        regions.push_back({{bounds.position.x + (bounds.size.x * 0.5f), bounds.position.y + (bounds.size.y * 0.5f)},
                           {bounds.size.x * 0.5f, bounds.size.y * 0.5f}});
    };

    for (const Platform *p : m_platforms)
    {
        addRegion(p);
    }
    for (const Monster *m : m_monsters)
    {
        addRegion(m);
    }
    for (const Hole *h : m_holes)
    {
        addRegion(h);
    }

    return regions;
}

void PlatformManager::spawnNextStep(const float playerHeightClimbed)
{
    std::uniform_real_distribution<float> xDist(
        Constants::PLATFORM_WIDTH * 0.5f,
        static_cast<float>(m_windowWidth) - (Constants::PLATFORM_WIDTH * 0.5f));

    const float previousSolidY = m_lastSolidY;

    std::uniform_real_distribution<float> solidGapDist(Constants::PLATFORM_HEIGHT * 2.0f, Constants::BAND_HEIGHT);
    const float newSolidX = xDist(m_rng);
    const float newSolidY = previousSolidY - solidGapDist(m_rng);

    m_platforms.push_back(createSolidPlatform(newSolidX, newSolidY));
    m_lastSolidY = newSolidY;
    m_lastSolidX = newSolidX;

    const float safeTop = newSolidY + (Constants::PLATFORM_HEIGHT * 1.5f);
    const float safeBottom = previousSolidY - (Constants::PLATFORM_HEIGHT * 1.5f);
    if (safeTop >= safeBottom)
    {
        return;
    }

    if (m_breakableBonusRoll(m_rng))
    {
        std::uniform_real_distribution<float> yDist(safeTop, safeBottom);
        constexpr int kMaxAttempts = 6;
        for (int attempt = 0; attempt < kMaxAttempts; ++attempt)
        {
            const float candidateX = xDist(m_rng);
            const float candidateY = yDist(m_rng);
            const auto occupied = collectOccupiedRegions();

            const bool overlaps = SpawnSafety::overlapsAny(
                {candidateX, candidateY},
                {Constants::PLATFORM_WIDTH * 0.5f, Constants::PLATFORM_HEIGHT * 0.5f},
                occupied, 8.0f);

            if (!overlaps)
            {
                m_platforms.push_back(createBreakablePlatform(candidateX, candidateY));
                break;
            }
        }
    }

    const bool hazardsUnlocked = playerHeightClimbed >= Constants::HAZARD_SAFE_START_HEIGHT;

    if (hazardsUnlocked && m_monsterBonusRoll(m_rng))
    {
        std::uniform_real_distribution<float> yDist(safeTop, safeBottom);
        constexpr int kMaxAttempts = 6;
        for (int attempt = 0; attempt < kMaxAttempts; ++attempt)
        {
            const float candidateX = xDist(m_rng);
            const float candidateY = yDist(m_rng);
            const auto occupied = collectOccupiedRegions();

            const bool overlaps = SpawnSafety::overlapsAny(
                {candidateX, candidateY},
                {Constants::MONSTER_WIDTH * 0.5f, Constants::MONSTER_HEIGHT * 0.5f},
                occupied, 10.0f);

            if (!overlaps)
            {
                m_monsters.push_back(createMonster(candidateX, candidateY));
                break;
            }
        }
    }

    if (hazardsUnlocked && m_difficulty == Constants::Difficulty::Hard && m_holeBonusRoll(m_rng))
    {
        std::uniform_real_distribution<float> yDist(safeTop, safeBottom);
        constexpr int kMaxAttempts = 6;
        const bool isLarge = m_holeSizeRoll(m_rng);
        const float radius = isLarge ? Constants::HOLE_LARGE_RADIUS : Constants::HOLE_SMALL_RADIUS;

        for (int attempt = 0; attempt < kMaxAttempts; ++attempt)
        {
            const float candidateX = xDist(m_rng);
            const float candidateY = yDist(m_rng);
            const auto occupied = collectOccupiedRegions();

            const bool overlaps = SpawnSafety::overlapsAny(
                {candidateX, candidateY},
                {radius, radius},
                occupied, 10.0f);

            if (!overlaps)
            {
                m_holes.push_back(createHole(candidateX, candidateY, isLarge));
                break;
            }
        }
    }
}

void PlatformManager::update(const float deltaTime)
{
    for (Platform *platform : m_platforms)
    {
        platform->update(deltaTime);
    }
    for (Monster *monster : m_monsters)
    {
        monster->update(deltaTime);
    }
    for (Hole *hole : m_holes)
    {
        hole->update(deltaTime);
    }
}

void PlatformManager::render(sf::RenderWindow &window)
{
    for (Hole *hole : m_holes)
    {
        hole->render(window);
    }
    for (Platform *platform : m_platforms)
    {
        platform->render(window);
    }
    for (Monster *monster : m_monsters)
    {
        monster->render(window);
    }
}

void PlatformManager::refresh(const float viewTop, const float playerHeightClimbed)
{
    const float despawnY = viewTop + static_cast<float>(m_windowHeight) + Constants::PLATFORM_HEIGHT;

    for (auto it = m_platforms.begin(); it != m_platforms.end();)
    {
        Platform *platform = *it;
        if (platform->getPosition().y > despawnY || platform->isExpired())
        {
            delete platform;
            it = m_platforms.erase(it);
        }
        else
        {
            ++it;
        }
    }

    bool needsMonsterRespawn = false;
    for (auto it = m_monsters.begin(); it != m_monsters.end();)
    {
        Monster *monster = *it;
        if (monster->getPosition().y > despawnY || monster->isDead())
        {
            delete monster;
            it = m_monsters.erase(it);
            needsMonsterRespawn = true;
        }
        else
        {
            ++it;
        }
    }

    if (needsMonsterRespawn && playerHeightClimbed >= Constants::HAZARD_SAFE_START_HEIGHT)
    {
        std::uniform_real_distribution<float> xDist(
            Constants::MONSTER_WIDTH * 0.5f,
            static_cast<float>(m_windowWidth) - (Constants::MONSTER_WIDTH * 0.5f));

        const float spawnY = viewTop - static_cast<float>(m_windowHeight);
        constexpr int kMaxAttempts = 8;

        for (int attempt = 0; attempt < kMaxAttempts; ++attempt)
        {
            const float candidateX = xDist(m_rng);
            const auto occupied = collectOccupiedRegions();

            const bool overlaps = SpawnSafety::overlapsAny(
                {candidateX, spawnY},
                {Constants::MONSTER_WIDTH * 0.5f, Constants::MONSTER_HEIGHT * 0.5f},
                occupied, 10.0f);

            if (!overlaps)
            {
                m_monsters.push_back(createMonster(candidateX, spawnY));
                break;
            }
        }
    }

    for (auto it = m_holes.begin(); it != m_holes.end();)
    {
        Hole *hole = *it;
        if (hole->getPosition().y > despawnY)
        {
            delete hole;
            it = m_holes.erase(it);
        }
        else
        {
            ++it;
        }
    }

    const float targetTop = viewTop - (static_cast<float>(m_windowHeight) * 0.5f);
    while (m_lastSolidY > targetTop)
    {
        spawnNextStep(playerHeightClimbed);
    }
}

const std::vector<Platform *> &PlatformManager::getPlatforms() const noexcept
{
    return m_platforms;
}

const std::vector<Monster *> &PlatformManager::getMonsters() const noexcept
{
    return m_monsters;
}

const std::vector<Hole *> &PlatformManager::getHoles() const noexcept
{
    return m_holes;
}

void PlatformManager::removeMonster(Monster *monster)
{
    const auto it = std::find(m_monsters.begin(), m_monsters.end(), monster);
    if (it != m_monsters.end())
    {
        delete *it;
        m_monsters.erase(it);
    }
}