#include "BattleSceneEnemyCreator.h"

// Создаёт врага указанного типа с заданным уровнем
BattleSceneEnemy* BattleSceneEnemyCreator::CreateEnemy(
    BattleSceneEnemyType type, int level) {
  // Нормализация уровня: ограничиваем допустимым диапазоном (1-99)
  if (level < 1) level = 1;
  if (level > 99) level = 99;

  // Модификатор уровня для масштабирования характеристик
  int lvl_modifier = level - 1;

  float max_health;

  float max_mana;

  float base_attack;

  float base_speed;

  float base_defence;

  float base_agility;

  float base_crit_chance;
  float base_crit_dmg;

  float exp_to_give;

  switch (type) {
    case (BattleSceneEnemyType::SLIME):

      max_health = 100.f + (40.f * lvl_modifier);

      max_mana = 50.f + (10.f * lvl_modifier);

      base_attack = 30.f + (20.f * lvl_modifier);

      base_speed = 100.f + (5.f * lvl_modifier);

      base_defence = 10.f + (5.f * lvl_modifier);

      base_agility = 10.f + (5.f * lvl_modifier);

      base_crit_chance = std::min(0.95f, 0.05f + (0.05f * lvl_modifier));
      base_crit_dmg = 1.1f + (0.5f * lvl_modifier);

      exp_to_give = 20.f + (30.f * lvl_modifier);

      return new BattleSceneEnemy(
          "Слизень", "Slime", max_health, max_health, max_mana, max_mana,
          base_attack, base_speed, base_speed, base_defence, base_agility,
          base_crit_chance, base_crit_dmg, level, exp_to_give,
          sf::Vector2f(0.f, 0.f), textures::battle_slime_big,
          textures::battle_slime_big);

    case (BattleSceneEnemyType::SKELETON):
      max_health = 50.f + (20.f * lvl_modifier);

      max_mana = 50.f + (10.f * lvl_modifier);

      base_attack = 50.f + (50.f * lvl_modifier);

      base_speed = 120.f + (20.f * lvl_modifier);

      base_defence = 5.f + (1.f * lvl_modifier);

      base_agility = 20.f + (10.f * lvl_modifier);

      base_crit_chance = std::min(0.95f, 0.10f + (0.08f * lvl_modifier));
      base_crit_dmg = 1.5f + (0.1f * lvl_modifier);

      exp_to_give = 40.f + (30.f * lvl_modifier);

      return new BattleSceneEnemy(
          "Скелет", "Skeleton", max_health, max_health, max_mana, max_mana,
          base_attack, base_speed, base_speed, base_defence, base_agility,
          base_crit_chance, base_crit_dmg, level, exp_to_give,
          sf::Vector2f(0.f, 0.f), textures::battle_slime_big,
          textures::battle_slime_big);

    case (BattleSceneEnemyType::ZOMBIE):
      max_health = 150.f + (60.f * lvl_modifier);

      max_mana = 10.f + (5.f * lvl_modifier);

      base_attack = 70.f + (30.f * lvl_modifier);

      base_speed = 90.f + (10.f * lvl_modifier);

      base_defence = 30.f + (10.f * lvl_modifier);

      base_agility = 10.f + (5.f * lvl_modifier);

      base_crit_chance = std::min(0.95f, 0.05f + (0.05f * lvl_modifier));
      base_crit_dmg = 1.1f + (0.5f * lvl_modifier);

      exp_to_give = 30.f + (40.f * lvl_modifier);

      return new BattleSceneEnemy(
          "Зомби", "Zombie", max_health, max_health, max_mana, max_mana,
          base_attack, base_speed, base_speed, base_defence, base_agility,
          base_crit_chance, base_crit_dmg, level, exp_to_give,
          sf::Vector2f(0.f, 0.f), textures::battle_slime_big,
          textures::battle_slime_big);

    // Обработка неизвестного типа врага
    default:
      std::cout << "Ошибка: неизвестный тип врага: " << static_cast<int>(type)
                << std::endl;
      return nullptr;
  }
}