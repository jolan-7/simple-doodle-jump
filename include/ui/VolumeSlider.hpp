#pragma once
#include <SFML/Graphics.hpp>

// A simple horizontal slider (0-100) drawn as a track + draggable
// handle, used for the volume control on the Settings screen.
class VolumeSlider
{
public:
    VolumeSlider(sf::Vector2f position, float width, int initialValue);

    // Call on mouse press/drag while the button is held; updates value
    // only if the click/drag position falls within the slider's track.
    void handleClickOrDrag(sf::Vector2i mousePosition);

    bool isPointOnTrack(sf::Vector2i mousePosition) const;

    int getValue() const;
    void setValue(int value0to100);

    void render(sf::RenderWindow &window);

private:
    void updateHandlePosition();

    sf::Vector2f m_position;
    float m_width;
    int m_value; // 0-100

    sf::RectangleShape m_track;
    sf::CircleShape m_handle;
};
