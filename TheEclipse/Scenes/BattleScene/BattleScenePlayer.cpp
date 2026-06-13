#include "BattleScenePlayer.h"

BattleScenePlayer::BattleScenePlayer(
    sf::String name, std::string type, float max_health, float real_health,
    float max_mana, float real_mana, float base_attack, float base_speed,
    float speed_left, float base_defence, float base_agility,
    float base_crit_chance, float base_crit_dmg, int lvl, sf::Vector2f pos,
    sf::Texture& mini_texture, float exp_to_next_lvl, float current_exp)
    : BattleSceneCharacter(name, type, max_health, real_health, max_mana,
                           real_mana, base_attack, base_speed, speed_left,
                           base_defence, base_agility, base_crit_chance,
                           base_crit_dmg, lvl, pos, mini_texture, mini_texture),
      m_exp_to_next_lvl(exp_to_next_lvl),
      m_current_exp(current_exp) {
  // Добавление стартовых навыков игрока
  AddSkill(&skills::fire_ball);
  AddSkill(&skills::meditation);
  AddSkill(&skills::prayer);
  AddSkill(&skills::small_regeneration);
  AddSkill(&skills::tough_up);
  AddSkill(&skills::freeze_wave);

  // Добавление стартовых предметов игрока
  AddItem(&items::bomb, 3);
  AddItem(&items::health_potion, 2);
  AddItem(&items::swiftness_potion, 2);
}

bool BattleScenePlayer::CanLevelUp() {
  return m_exp_to_next_lvl <= m_current_exp;
}

float BattleScenePlayer::getEXPToNextLVL() {
  return m_exp_to_next_lvl - m_current_exp;
}

void BattleScenePlayer::GiveExp(float exp) { m_current_exp += exp; }

void BattleScenePlayer::LevelUP() {
  // Нельзя повысить уровень, если не хватает опыта или достигнут максимальный
  // уровень
  if (!CanLevelUp()) return;

	// Повышаем уровень несколько раз подряд, если опыта хватает
	while (CanLevelUp() && m_level < 99) {

		m_max_health += 20.f;
		m_real_health = m_max_health; // Полное лечение при повышении уровня

    m_max_mana += 10.f;
    m_real_mana = m_max_mana;  // Полное восстановление маны

    m_base_attack += 10.f;

    m_base_speed += 10.f;

    m_base_defence += 10.f;

    m_base_agility += 10.f;

		m_base_crit_chance += 0.05f;
		m_base_crit_dmg += 0.1f;

    m_level++;

		m_current_exp -= m_exp_to_next_lvl;
		m_exp_to_next_lvl += 100;
	}

    if (m_level >= 99) {
        m_current_exp = 0;
        m_exp_to_next_lvl = 99999;
    }

}

void BattleScenePlayer::AddItemToChosen(Item* item) {
  if (item == nullptr || m_chosen_items.size() >= 6) return;

  // Проверка на уникальность - запрет на наличие одинаковых предметов
  for (Item* it : m_chosen_items) {
    if (it != nullptr && it->getName() == item->getName()) {
      return;
    }
  }
  m_chosen_items.push_back(item);
}

void BattleScenePlayer::RemoveItemFromChosen(Item* item) {
  if (item == nullptr) return;

  // Идиома erase-remove для удаления элемента
  std::vector<Item*>::iterator it =
      std::remove(m_chosen_items.begin(), m_chosen_items.end(), item);

  if (it != m_chosen_items.end()) {
    m_chosen_items.erase(it, m_chosen_items.end());
  }
}

void BattleScenePlayer::AddSkillToChosen(Skill* skill) {
  if (skill == nullptr || m_chosen_skills.size() >= 6) return;

  // Проверка на уникальность - запрет на наличие одинаковых навыков
  for (Skill* skl : m_chosen_skills) {
    if (skl != nullptr && skl->getName() == skill->getName()) {
      return;
    }
  }
  m_chosen_skills.push_back(skill);
}

void BattleScenePlayer::RemoveSkillFromChosen(Skill* skill) {
  if (skill == nullptr) return;

  std::vector<Skill*>::iterator it =
      std::remove(m_chosen_skills.begin(), m_chosen_skills.end(), skill);

  if (it != m_chosen_skills.end()) {
    m_chosen_skills.erase(it, m_chosen_skills.end());
  }
}

// Добавляет предмет в общий инвентарь
void BattleScenePlayer::AddItem(Item* item, int x) {
  if (item == nullptr) return;

  // Поиск существующего предмета в инвентаре
  for (Item* it : m_items) {
    if (it != nullptr && it->getName() == item->getName()) {
      it->addCount(x);  // Увеличиваем количество существующего предмета
      return;
    }
  }

  item->addCount(x);
  m_items.push_back(item);

  // Попытка экипировки нового предмета
  AddItemToChosen(item);
}

// Добавляет навык в список навыков
void BattleScenePlayer::AddSkill(Skill* skill) {
  if (skill == nullptr) return;

  // Проверка на уникальность навыка
  for (Skill* skl : m_skills) {
    if (skl != nullptr && skl->getName() == skill->getName()) {
      return;
    }
  }

  m_skills.push_back(skill);

  // Попытка добавления нового навыка к используемым 6
  AddSkillToChosen(skill);
}

std::vector<Skill*> BattleScenePlayer::getChosenSkills() {
  return m_chosen_skills;
}
std::vector<Item*> BattleScenePlayer::getChosenItems() {
  return m_chosen_items;
}