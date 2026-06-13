#pragma once

#include "../Scenes/BattleScene/BattleSceneCharacter.h"
#include "../Scenes/BattleScene/BattleSceneSkills.h"
#include "BattleButton.h"

// Кнопка предмета для боевой сцены
// Расширяет BattleButton, добавляя недоступнкпное состояния (когда предмета
// больше не осталось)
class ItemButton : public BattleButton {
  const sf::Texture& m_texture_unavailable;
  BattleSceneCharacter* m_player;
  Item* m_item;
  sf::Color m_color_unavailable;
  bool m_is_available;

 public:
  ItemButton(const sf::Texture& texture_button_non_chosen,
             const sf::Texture& texture_button_chosen,
             const sf::Texture& texture_pressed,
             const sf::Texture& texture_unavailable,
             const sf::Vector2f& start_pos, std::string new_name,
             sf::String text1, const sf::Font& font1, sf::Color new_color1,
             sf::Color new_color2, sf::Color new_color3, sf::Color new_color4,
             int s, BattleSceneCharacter* player, Item* item,
             sf::Vector2f offset = sf::Vector2f(0, 0))
      : BattleButton(texture_button_non_chosen, texture_button_chosen,
                     texture_pressed, start_pos, new_name, text1, font1,
                     new_color1, new_color2, new_color3, s, offset),
        m_texture_unavailable(texture_unavailable),
        m_player(player),
        m_item(item),
        m_color_unavailable(new_color4) {
    // Проверяем доступность предмета при создании
    m_is_available = isAvailable();

    // Если предмет недоступен, сразу переключаем в недоступное состояние
    if (!isAvailable()) {
      text.setFillColor(m_color_unavailable);
      sprite.setTexture(m_texture_unavailable);
    }
  }

  bool isAvailable() { return m_item->CanUse(); }

  // Обновляет состояние кнопки при изменении количества предмета
  void Update() {
    // Состояние обновляется только в том случае, если оно изменилось
    if (!isAvailable() && m_is_available) {
      text.setFillColor(m_color_unavailable);
      sprite.setTexture(m_texture_unavailable);
      m_is_available = false;
    }
    if (isAvailable() && !m_is_available) {
      text.setFillColor(color_non_chosen);
      sprite.setTexture(texture_non_chosen);
      m_is_available = true;
    }
  }

  Item* getItem() { return m_item; }

  void setText(sf::String new_text) { text.setString(new_text); }
};