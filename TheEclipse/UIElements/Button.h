#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

// Класс интерактивной кнопки для пользовательского интерфейса
class Button {
 protected:
  const sf::Texture& texture_non_chosen;
  const sf::Texture& texture_chosen;

  const sf::Font& font;
  sf::Text text;

  sf::Sprite sprite;

  sf::Color color_chosen;
  sf::Color color_non_chosen;
  sf::FloatRect bounds;  // Границы кнопки для проверки коллизий
  std::string name;
  bool isChosen = false;
  int text_size;
  sf::Vector2f m_offset;  // Смещение текста относительно спрайта

 public:
  Button(const sf::Texture& texture_button_non_chosen,
         const sf::Texture& texture_button_chosen,
         const sf::Vector2f& start_pos, std::string new_name, sf::String text1,
         const sf::Font& font1, sf::Color new_color1, sf::Color new_color2,
         int s, sf::Vector2f offset = sf::Vector2f(0, 0));

  // Проверяет, находится ли курсор в пределах кнопки
  bool IsCursorCollision(sf::Vector2f cursor_pos);

  bool GetIsChosen();

  sf::Sprite& GetSprite();
  std::string GetName();
  sf::Text& GetText();

  // Колбэк, вызываемый при нажатии на кнопку
  std::function<void()> onClick;

  void SetChosen();
  void SetNonChosen();

  void SetPosition(sf::Vector2f new_pos);
  void UpdateInfoText(const sf::String& infoStr, sf::Vector2f enemyPos,
                      float enemyHeight);
};