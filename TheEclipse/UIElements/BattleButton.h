#pragma once
#include "Button.h"

// Класс кнопки для боевой сцены
// Расширяет базовый Button, добавляя третье состояние - "Нажата"
// Используется для отображения выбранного действия в бою
class BattleButton : public Button {
 protected:
  bool isPressed;
  const sf::Texture& m_texture_pressed;
  sf::Color m_color_pressed;

 public:
  BattleButton(const sf::Texture& texture_button_non_chosen,
               const sf::Texture& texture_button_chosen,
               const sf::Texture& texture_pressed,
               const sf::Vector2f& start_pos, std::string new_name,
               sf::String text1, const sf::Font& font1, sf::Color new_color1,
               sf::Color new_color2, sf::Color new_color3, int s,
               sf::Vector2f offset = sf::Vector2f(0, 0))
      : Button(texture_button_non_chosen, texture_button_chosen, start_pos,
               new_name, text1, font1, new_color1, new_color2, s, offset),
        isPressed(false),
        m_texture_pressed(texture_pressed),
        m_color_pressed(new_color3) {}

  // Устанавливает состояние нажатия кнопки
  void setIsPressed(bool pressed) {
    if (isPressed != pressed) {  // Состояние изменяется только если оно
                                 // действительно поменялось
      isPressed = pressed;
      if (isPressed) {
        text.setFillColor(m_color_pressed);
        sprite.setTexture(m_texture_pressed);
      } else {
        text.setFillColor(color_non_chosen);
        sprite.setTexture(texture_non_chosen);
      }
    }
  }

  bool getPressed() { return isPressed; }
};