#include "ui/VolumeSlider.hpp"
#include <algorithm>

VolumeSlider::VolumeSlider(sf::Vector2f position, float width, int initialValue)
    : m_position(position),
      m_width(width),
      m_value(std::clamp(initialValue, 0, 100)),
      m_track({width, 8.f}),
      m_handle(12.f)
{
    m_track.setPosition(m_position);
    m_track.setFillColor(sf::Color(200, 200, 200));

    m_handle.setFillColor(sf::Color(90, 140, 220));
    m_handle.setOrigin({12.f, 12.f});
    updateHandlePosition();
}

void VolumeSlider::updateHandlePosition()
{
    float t = static_cast<float>(m_value) / 100.f;
    float handleX = m_position.x + t * m_width;
    float handleY = m_position.y + 4.f;
    m_handle.setPosition({handleX, handleY});
}

bool VolumeSlider::isPointOnTrack(sf::Vector2i mousePosition) const
{
    sf::FloatRect clickableArea({m_position.x - 10.f, m_position.y - 15.f}, {m_width + 20.f, 40.f});
    return clickableArea.contains({static_cast<float>(mousePosition.x), static_cast<float>(mousePosition.y)});
}

void VolumeSlider::handleClickOrDrag(sf::Vector2i mousePosition)
{
    float relativeX = static_cast<float>(mousePosition.x) - m_position.x;
    float t = std::clamp(relativeX / m_width, 0.f, 1.f);
    m_value = static_cast<int>(t * 100.f + 0.5f);
    updateHandlePosition();
}

int VolumeSlider::getValue() const
{
    return m_value;
}

void VolumeSlider::setValue(int newValue)
{
    m_value = std::clamp(newValue, 0, 100);
    updateHandlePosition();
}

void VolumeSlider::render(sf::RenderWindow &window)
{
    window.draw(m_track);
    window.draw(m_handle);
}
