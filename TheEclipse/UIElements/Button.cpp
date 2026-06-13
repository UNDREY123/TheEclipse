#include "Button.h"

// Проверяет, находится ли курсор в пределах кнопки
bool Button::IsCursorCollision(sf::Vector2f cursor_pos) {
  return bounds.contains(cursor_pos);
}

sf::Sprite& Button::GetSprite() { return sprite; }

sf::Text& Button::GetText() { return text; }

std::string Button::GetName() { return name; }

// Переключает кнопку в выбранное состояние
// Меняет текстуру и цвет текста, но только если кнопка ещё не выбрана
void Button::SetChosen() {
  if (!isChosen) {
    text.setFillColor(color_chosen);
    sprite.setTexture(texture_chosen);
    sprite.setOrigin(sf::Vector2f(texture_chosen.getSize().x / 2,
                                  texture_chosen.getSize().y / 2));
    bounds = sprite.getGlobalBounds();
    isChosen = true;
  }
}

void Button::SetNonChosen() {
  if (isChosen) {
    text.setFillColor(color_non_chosen);
    sprite.setTexture(texture_non_chosen);
    sprite.setOrigin(sf::Vector2f(texture_non_chosen.getSize().x / 2,
                                  texture_non_chosen.getSize().y / 2));
    bounds = sprite.getGlobalBounds();
    isChosen = false;
  }
}

Button::Button(const sf::Texture& texture_button_non_chosen,
               const sf::Texture& texture_button_chosen,
               const sf::Vector2f& start_pos, std::string new_name,
               sf::String text1, const sf::Font& font1, sf::Color new_color1,
               sf::Color new_color2, int s, sf::Vector2f offset)
    : texture_non_chosen(texture_button_non_chosen),
      texture_chosen(texture_button_chosen),
      font(font1),
      sprite(texture_button_non_chosen),  // Начинает с обычной текстуры
      text(font1),
      color_chosen(new_color1),
      color_non_chosen(new_color2),
      name(new_name),
      text_size(s),
      m_offset(offset) {
  sf::FloatRect spriteBounds = sprite.getLocalBounds();
  sprite.setOrigin(
      sf::Vector2f(spriteBounds.size.x / 2.f, spriteBounds.size.y / 2.f));

  sprite.setPosition(start_pos);

  text.setString(text1);
  text.setCharacterSize(text_size);

  text.setFillColor(color_non_chosen);

  sf::FloatRect textBounds = text.getLocalBounds();
  text.setOrigin(
      sf::Vector2f(textBounds.size.x / 2.f, textBounds.size.y / 2.f));

  text.setPosition(start_pos + offset);

  bounds = sprite.getGlobalBounds();
}

bool Button::GetIsChosen() { return isChosen; }

void Button::UpdateInfoText(const sf::String& infoStr, sf::Vector2f enemyPos,
                            float enemyHeight) {
  text.setString(infoStr);
  sf::FloatRect textBounds = text.getLocalBounds();
  text.setOrigin(sf::Vector2f(textBounds.size.x / 2.f, 0.f));
  text.setPosition(
      sf::Vector2f(enemyPos.x, enemyPos.y + (enemyHeight / 2.f) + 45.f));
}

void Button::SetPosition(sf::Vector2f new_pos) {
  sprite.setPosition(new_pos);
  text.setPosition(new_pos + m_offset);
  bounds = sprite.getGlobalBounds();
}