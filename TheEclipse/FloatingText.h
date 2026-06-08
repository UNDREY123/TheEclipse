#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

class FloatingText {

    sf::Text m_text;
    sf::Vector2f m_position;

    float m_lifetime = 2600.f;
    float m_max_lifetime = 2600.f;
    float m_speed = 0.25f;

public:
    FloatingText(const sf::String& value, sf::Vector2f startPos, sf::Color color, const sf::Font& font) : m_text(font){

        m_text.setString(value);
        m_text.setCharacterSize(28);
        m_text.setFillColor(color);
        m_text.setOutlineColor(sf::Color::Black);
        m_text.setOutlineThickness(2.f);

        m_text.setOrigin(sf::Vector2f(m_text.getLocalBounds().size.x / 2.f, m_text.getLocalBounds().size.y / 2.f));

        m_position = startPos;
        m_text.setPosition(m_position);
    }


    bool Update(float time) {
        m_lifetime -= time;
        if (m_lifetime <= 0.f) return false;

        m_position.y -= time * m_speed;
        m_text.setPosition(m_position);


        float alphaProgress = m_lifetime / m_max_lifetime;

        sf::Color currentColor = m_text.getFillColor();
        currentColor.a = static_cast<std::uint8_t>(255 * alphaProgress);
        m_text.setFillColor(currentColor);

        sf::Color currentOutline = m_text.getOutlineColor();
        currentOutline.a = static_cast<std::uint8_t>(255 * alphaProgress);
        m_text.setOutlineColor(currentOutline);

        return true;
    }

    sf::Text& GetText() { return m_text; }
};