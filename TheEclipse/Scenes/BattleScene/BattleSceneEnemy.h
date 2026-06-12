#pragma once
#include <SFML/Graphics.hpp>

#include "../../UIElements/Button.h";
#include "BattleSceneCharacter.h";

class BattleSceneEnemy : public BattleSceneCharacter {
  float m_exp_given;

 public:
  BattleSceneEnemy(std::string name, std::string type, float max_health,
                   float real_health, float max_mana, float real_mana,
                   float base_attack, float base_speed, float speed_left,
                   float base_defence, float base_agility,
                   float base_crit_chance, float base_crit_dmg, int lvl,
                   int exp, sf::Vector2f pos, sf::Texture& texture,
                   sf::Texture& mini_texture);

  const float getExp();
};