#pragma once
#include <SFML/Graphics.hpp>

enum class ConditionType : char { BUFF, DEBUFF };

// Перечисление типов целей для эффектов
// SINGLE - одна цель
// ALL - все цели
// SELF - на себя

enum class TargetType { SINGLE, ALL, SELF };

// Класс, представляющий временный эффект персонажа
class Condition {
 public:
  ConditionType m_type = ConditionType::BUFF;

  sf::String m_name = "NULL";

  // Мультипликативные модификаторы

  float m_attack_mult = 1.f;
  float m_speed_mult = 1.f;
  float m_defence_mult = 1.f;
  float m_agility_mult = 1.f;
  float m_health_mult = 1.f;
  float m_mana_mult = 1.f;

  float m_crit_chance_mult = 1.f;
  float m_crit_dmg_mult = 1.f;

  // Аддитивные модификаторы

  float m_attack_add = 0.f;
  float m_speed_add = 0.f;
  float m_defence_add = 0.f;
  float m_agility_add = 0.f;
  float m_health_add = 0.f;
  float m_mana_add = 0.f;

  float m_crit_chance_add = 0.f;
  float m_crit_dmg_add = 0.f;

  // Периодические эффекты

  float m_dot_damage = 0.f;
  float m_hot_healing = 0.f;

  float m_mana_dot_damage = 0.f;
  float m_mana_hot_healing = 0.f;

  int duration = 1;

  bool isExpired() { return duration <= 0; }
  void update() { duration--; }
};