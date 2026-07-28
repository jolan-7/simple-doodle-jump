#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

#include <unordered_map>
#include <memory>
#include <string>
#include <stdexcept>
#include <utility>
#include <cstddef>

// Traits template to abstract SFML's varying resource-loading API method names across types
// (e.g. sf::Texture::loadFromFile vs sf::Font::openFromFile in SFML 3).
template <typename T>
struct ResourceLoader
{
    [[nodiscard]] static bool load(T &resource, const std::string &path)
    {
        return resource.loadFromFile(path);
    }
};

// Specialization for sf::Font matching SFML 3 API conventions.
template <>
struct ResourceLoader<sf::Font>
{
    [[nodiscard]] static bool load(sf::Font &resource, const std::string &path)
    {
        return resource.openFromFile(path);
    }
};

// Generic RAII resource cache and manager.
// Ensures heavy disk resources (Textures, Fonts, SoundBuffers) are loaded exactly once and recycled.
template <typename T>
class ResourceManager
{
public:
    ResourceManager() = default;
    ~ResourceManager() = default;

    ResourceManager(const ResourceManager &) = delete;
    ResourceManager &operator=(const ResourceManager &) = delete;
    ResourceManager(ResourceManager &&) noexcept = default;
    ResourceManager &operator=(ResourceManager &&) noexcept = default;

    // Retrieves an existing cached resource reference, or loads and caches it on first request.
    [[nodiscard]] T &get(const std::string &baseDir, const std::string &fileName)
    {
        std::string key;
        key.reserve(baseDir.size() + fileName.size());
        key.append(baseDir).append(fileName);

        const auto it = m_resources.find(key);
        if (it != m_resources.end())
        {
            return *(it->second);
        }

        auto resource = std::make_unique<T>();
        if (!ResourceLoader<T>::load(*resource, key))
        {
            throw std::runtime_error("ResourceManager: Failed to load resource from path: " + key);
        }

        T &ref = *resource;
        m_resources.emplace(std::move(key), std::move(resource));
        return ref;
    }

    // Checks whether a given resource key is currently present in the cache.
    [[nodiscard]] bool contains(const std::string &baseDir, const std::string &fileName) const
    {
        return m_resources.contains(baseDir + fileName);
    }

    // Clears all managed resource instances.
    void clear() noexcept
    {
        m_resources.clear();
    }

    // Returns the total number of unique resources currently loaded in cache.
    [[nodiscard]] std::size_t size() const noexcept
    {
        return m_resources.size();
    }

private:
    std::unordered_map<std::string, std::unique_ptr<T>> m_resources;
};