#pragma once
#include <SFML/Graphics.hpp>

#include "../../NameSpaces/Items.h"
#include "../../NameSpaces/Skills.h"
#include "BattleSceneCondition.h";

// Перечисление типов врагов в боевой сцене
enum class BattleSceneEnemyType { SLIME, SKELETON, ZOMBIE };

// Базовый класс для всех персонажей в боевой сцене
class BattleSceneCharacter {
 protected:
  sf::String m_name = "NULL";
  std::string m_type = "NULL";

  float m_max_health = 100.f;
  float m_real_health = 100.f;

  float m_max_mana = 50.f;
  float m_real_mana = 50.f;

  float m_base_attack = 20.f;

  float m_base_speed = 100.f;
  float m_speed_left = 100.f;

  float m_base_defence = 10.f;

  float m_base_agility = 10.f;

  float m_base_crit_chance = 0.05f;
  float m_base_crit_dmg = 1.2f;

  float m_hp_decrese = 0.f;   // Накопленное уменьшение HP
  float m_hp_increase = 0.f;  // Накопленное увеличение HP

  int m_level = 1;

  sf::Vector2f m_pos = sf::Vector2f(0.f, 0.f);

  sf::Sprite m_sprite;
  sf::Sprite m_mini_sprite;

  std::vector<Condition> m_conditions_array;

  std::vector<Skill*> m_skills;

  std::vector<Item*> m_items;

 public:
  BattleSceneCharacter(sf::String name, std::string type, float max_health,
                       float real_health, float max_mana, float real_mana,
                       float base_attack, float base_speed, float speed_left,
                       float base_defence, float base_agility,
                       float base_crit_chance, float base_crit_dmg, int lvl,
                       sf::Vector2f pos, sf::Texture& texture,
                       sf::Texture& mini_texture);

  virtual ~BattleSceneCharacter() = default;

  // Управление эффектами

  void AddCondition(const Condition& cond);
  void UpdateConditions();
  void ApplyOverTimeEffects();

  // Геттеры характеристик (с учётом эффектов)

  const float getRealSpeed();
  const float getRealMaxHP();
  const float getRealMaxMana();
  const float getRealAttack();
  const float getRealAgility();
  const float getRealDefence();
  const float getRealCritChance();
  const float getRealCritDMG();

  // Геттеры базовых характеристик

  const float getBaseSpeed();
  const float getBaseHP();
  const float getBaseMana();
  const float getBaseAttack();
  const float getBaseAgility();
  const float getBaseDefence();
  const float getBaseCritChance();
  const float getBaseCritDMG();

  // Геттеры текущих значений Здоровья и Маны

  const float getRealHP();
  const float getRealMana();

  float getHpDecrease();
  float getHpIncrease();

  int getLVL();

  void setCurrentHP(float HP);
  void setCurrentMana(float mana);
  void setSpeedLeft(float sp);

  // Получить оставшееся время до хода
  float getSpeedLeft();

  std::string getName();

  // Получить урон (с учётом защиты)
  void TakeDamage(float raw_damage);

  bool isDead();

  // Работа со спрайтами

  sf::Sprite& getMiniSprite();
  sf::Vector2f getMiniSpritePosition();
  void setMiniSpritePosition(sf::Vector2f pos);
  void setMainSpritePosition(sf::Vector2f new_pos);
  sf::Sprite& getMainSprite();
  sf::Vector2f getMainSpritePosition();

  // Работа с навыками и предметами
  std::vector<Skill*> getSkills();
  std::vector<Item*> getItems();
  size_t getConditionsCount() const;

  virtual void AddItem(Item* item, int x);

  virtual void AddSkill(Skill* skill);
};