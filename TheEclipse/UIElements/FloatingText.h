#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

// Класс для создания вылетающего текста (урон, лечение)
class FloatingText {

    sf::Text m_text;
    sf::Vector2f m_position;

    float m_lifetime = 1000.f;
    float m_max_lifetime = 1000.f;
    float m_speed = 25.f;
    sf::Clock m_life_clock;

public:
    FloatingText(const sf::String& value, sf::Vector2f startPos, sf::Color color, const sf::Font& font) : m_text(font){

        m_text.setString(value);
        m_text.setCharacterSize(28);
        m_text.setFillColor(color);
        m_text.setOutlineColor(sf::Color::Black);
        m_text.setOutlineThickness(2.f);

        m_text.setOrigin(sf::Vector2f(m_text.getLocalBounds().size.x / 2.f, m_text.getLocalBounds().size.y / 2.f));

        // Случайное смещение для разброса текста
        float randomOffsetX = static_cast<float>(rand() % 41 - 20);
        float randomOffsetY = static_cast<float>(rand() % 31 - 15);

        m_position = sf::Vector2f(startPos.x + randomOffsetX, startPos.y + randomOffsetY);
        m_text.setPosition(m_position);

        m_life_clock.restart(); // Запускаем таймер жизни
    }

    // Обновление состояние текста
    bool Update() {

        float elapsedSeconds = m_life_clock.getElapsedTime().asSeconds();

        // Если время жизни истекло, в озвращаем false для удаления
        if (elapsedSeconds >= m_lifetime) return false;

        m_lifetime -= elapsedSeconds;

        m_text.setPosition(sf::Vector2f(m_position.x, m_position.y - (m_speed * elapsedSeconds)));

        // Вычисление прозрачности: чем дольше живёт текст, тем прозрачнее
        float alphaProgress = 1.0f - (elapsedSeconds / m_max_lifetime);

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