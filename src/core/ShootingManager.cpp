#include "core/ShootingManager.hpp"

#include <algorithm>

namespace
{
    [[nodiscard]] float getFireInterval(const Constants::Difficulty difficulty) noexcept
    {
        switch (difficulty)
        {
        case Constants::Difficulty::Easy:
            return Constants::FIRE_INTERVAL_EASY;
        case Constants::Difficulty::Medium:
            return Constants::FIRE_INTERVAL_MEDIUM;
        case Constants::Difficulty::Hard:
            return Constants::FIRE_INTERVAL_HARD;
        }
        return Constants::FIRE_INTERVAL_MEDIUM;
    }
}

ShootingManager::ShootingManager(ResourceManager<sf::Texture> &textures, const Constants::Difficulty difficulty)
    : m_textures(textures),
      m_fireInterval(getFireInterval(difficulty))
{
}

ShootingManager::~ShootingManager()
{
    for (const Bullet *bullet : m_bullets)
    {
        delete bullet;
    }
}

void ShootingManager::handleFiring(const bool triggerHeld, const sf::Vector2f muzzlePosition, bool &firedThisFrame)
{
    firedThisFrame = false;

    if (!triggerHeld)
    {
        return;
    }

    if (m_cooldownRemaining <= 0.0f)
    {
        auto *bullet = new Bullet(m_textures.get(Constants::Paths::ASSETS_DIR, Constants::Assets::BULLET));
        bullet->setPosition(muzzlePosition);
        m_bullets.push_back(bullet);

        m_cooldownRemaining = m_fireInterval;
        firedThisFrame = true;
    }
}

void ShootingManager::update(const float deltaTime, const float viewTop, const unsigned int windowHeight)
{
    if (m_cooldownRemaining > 0.0f)
    {
        m_cooldownRemaining -= deltaTime;
    }

    const float offscreenY = viewTop - static_cast<float>(windowHeight);

    for (Bullet *bullet : m_bullets)
    {
        bullet->update(deltaTime);

        if (bullet->getPosition().y < offscreenY)
        {
            bullet->markExpired();
        }
    }

    // Modern C++20 idiom for conditional cleanup & container removal
    std::erase_if(m_bullets, [](Bullet *bullet) {
        if (bullet->isExpired())
        {
            delete bullet;
            return true;
        }
        return false;
    });
}

void ShootingManager::render(sf::RenderWindow &window)
{
    for (Bullet *bullet : m_bullets)
    {
        bullet->render(window);
    }
}

const std::vector<Bullet *> &ShootingManager::getBullets() const noexcept
{
    return m_bullets;
}

void ShootingManager::removeBullet(Bullet *bullet)
{
    const auto it = std::find(m_bullets.begin(), m_bullets.end(), bullet);
    if (it != m_bullets.end())
    {
        delete *it;
        m_bullets.erase(it);
    }
}