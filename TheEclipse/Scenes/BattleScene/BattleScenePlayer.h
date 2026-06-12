#pragma once
#include "BattleSceneCharacter.h"

// Класс игрока в боевой сцене
// Добавляет к классу BattleSceneCharacter механику опыта, уровня, выбранных
// предметов и навыков

class BattleScenePlayer : public BattleSceneCharacter {
  float m_exp_to_next_lvl;
  float m_current_exp;

  std::vector<Item*> m_chosen_items;    // Выбранные предметы из инвентаря
  std::vector<Skill*> m_chosen_skills;  // Выбранные навыки из списка навыков
 public:
  BattleScenePlayer(sf::String name, std::string type, float max_health,
                    float real_health, float max_mana, float real_mana,
                    float base_attack, float base_speed, float speed_left,
                    float base_defence, float base_agility,
                    float base_crit_chance, float base_crit_dmg, int lvl,
                    sf::Vector2f pos, sf::Texture& mini_texture,
                    float exp_to_next_lvl, float current_exp);

  bool CanLevelUp();

  float getEXPToNextLVL();

  void GiveExp(float exp);

  // Повышает уровень игрока, увеличивает характеристики и лечит персонажа
  void LevelUP();

  void AddItemToChosen(Item* item);
  void RemoveItemFromChosen(Item* item);

  void AddSkillToChosen(Skill* skill);
  void RemoveSkillFromChosen(Skill* skill);

  void AddItem(Item* item, int x);

  void AddSkill(Skill* skill);

  // Геттеры для получения выбранных предметов и навыков
  std::vector<Skill*> getChosenSkills();
  std::vector<Item*> getChosenItems();
};