#include "BattleSceneCharacter.h"

// Конструктор персонажа
BattleSceneCharacter::BattleSceneCharacter(
    sf::String name, std::string type, float max_health, float real_health,
    float max_mana, float real_mana, float base_attack, float base_speed,
    float speed_left, float base_defence, float base_agility,
    float base_crit_chance, float base_crit_dmg, int lvl, sf::Vector2f pos,
    sf::Texture& texture, sf::Texture& mini_texture)
    : m_sprite(texture), m_mini_sprite(mini_texture) {
  m_name = name;
  m_type = type;

  m_max_health = max_health;
  m_real_health = real_health;

  m_max_mana = max_mana;
  m_real_mana = real_mana;

  m_base_attack = base_attack;

  m_base_speed = base_speed;
  m_speed_left = speed_left;

  m_base_defence = base_defence;

  m_base_agility = base_agility;

  m_base_crit_chance = base_crit_chance;
  m_base_crit_dmg = base_crit_dmg;

  m_level = lvl;

  m_pos = pos;

  // Устанавливаем центр мини-спрайта в середину для корректного
  // позиционирования
  m_mini_sprite.setOrigin(
      sf::Vector2f(mini_texture.getSize().x / 2, mini_texture.getSize().y / 2));
}

void BattleSceneCharacter::AddCondition(const Condition& cond) {
  m_conditions_array.push_back(cond);
}

// Обновляет длительность всех эффектов и удаляет истёкшие
void BattleSceneCharacter::UpdateConditions() {
  for (Condition& cond : m_conditions_array) {
    cond.update();
  }

  // Удаляем эффекты с истёкшей длительностью
  m_conditions_array.erase(
      std::remove_if(m_conditions_array.begin(), m_conditions_array.end(),
                     [](Condition& c) { return c.isExpired(); }),
      m_conditions_array.end());
}

// Применяет периодические эффекты (DoT/HoT)
void BattleSceneCharacter::ApplyOverTimeEffects() {
  float total_HOT = 0.f;
  float total_DOT = 0.f;

  float total_mana_HOT = 0.f;
  float total_mana_DOT = 0.f;

  // Используется const ссылка, так как только читаются значения
  for (const Condition& cond : m_conditions_array) {
    total_mana_HOT += cond.m_mana_hot_healing;
    total_mana_DOT += cond.m_mana_dot_damage;
    total_HOT += cond.m_hot_healing;
    total_DOT += cond.m_dot_damage;
  }
  if (total_DOT > 0.f) {
    setCurrentHP(m_real_health - total_DOT);
  }
  if (total_HOT > 0.f) {
    setCurrentHP(m_real_health + total_HOT);
  }

  if (total_mana_DOT > 0.f) setCurrentMana(m_real_mana - total_mana_DOT);
  if (total_mana_HOT > 0.f) setCurrentMana(m_real_mana + total_mana_HOT);
}

// Геттеры характеристик с учётом эффектов (все используют const ссылки для
// чтения)
const float BattleSceneCharacter::getRealSpeed() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_speed_add;
    total_mult *= cond.m_speed_mult;
  }
  return m_base_speed * total_mult + total_add;
}
const float BattleSceneCharacter::getRealMaxHP() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_health_add;
    total_mult *= cond.m_health_mult;
  }
  return m_max_health * total_mult + total_add;
}

const float BattleSceneCharacter::getRealMaxMana() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_mana_add;
    total_mult *= cond.m_mana_mult;
  }
  return m_max_mana * total_mult + total_add;
}

const float BattleSceneCharacter::getRealAttack() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_attack_add;
    total_mult *= cond.m_attack_mult;
  }
  return m_base_attack * total_mult + total_add;
}

const float BattleSceneCharacter::getRealAgility() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_agility_add;
    total_mult *= cond.m_agility_mult;
  }
  return m_base_agility * total_mult + total_add;
}

const float BattleSceneCharacter::getRealDefence() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_defence_add;
    total_mult *= cond.m_defence_mult;
  }
  return m_base_defence * total_mult + total_add;
}

const float BattleSceneCharacter::getRealCritChance() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_crit_chance_add;
    total_mult *= cond.m_crit_chance_mult;
  }
  return m_base_crit_chance * total_mult + total_add;
}

const float BattleSceneCharacter::getRealCritDMG() {
  float total_add = 0.f;
  float total_mult = 1.f;

  for (const Condition& cond : m_conditions_array) {
    total_add += cond.m_crit_dmg_add;
    total_mult *= cond.m_crit_dmg_mult;
  }
  return m_base_crit_dmg * total_mult + total_add;
}
// Геттеры базовых характеристик
const float BattleSceneCharacter::getBaseSpeed() { return m_base_speed; }
const float BattleSceneCharacter::getBaseHP() { return m_max_health; }
const float BattleSceneCharacter::getBaseMana() { return m_max_mana; }
const float BattleSceneCharacter::getBaseAttack() { return m_base_attack; }
const float BattleSceneCharacter::getBaseAgility() { return m_base_agility; }
const float BattleSceneCharacter::getBaseDefence() { return m_base_defence; }

const float BattleSceneCharacter::getRealHP() { return m_real_health; }
const float BattleSceneCharacter::getRealMana() { return m_real_mana; }

const float BattleSceneCharacter::getBaseCritChance() {
  return m_base_crit_chance;
}
const float BattleSceneCharacter::getBaseCritDMG() { return m_base_crit_dmg; }

int BattleSceneCharacter::getLVL() { return m_level; }

// Установка текущего здоровья с проверкой границ
void BattleSceneCharacter::setCurrentHP(float HP) {
  // Сохранение изменений для статистики
  if (HP > m_real_health)
    m_hp_increase = HP - m_real_health;
  else if (HP < m_real_health)
    m_hp_decrese = m_real_health - HP;

  m_real_health = HP;

  // Ограничивание значений
  if (m_real_health > getRealMaxHP()) m_real_health = getRealMaxHP();
  if (m_real_health < 0.f) m_real_health = 0.f;
}

// Установка текущей маны с проверкой границ
void BattleSceneCharacter::setCurrentMana(float mana) {
  m_real_mana = mana;
  if (m_real_mana > getRealMaxMana()) m_real_mana = getRealMaxMana();
  if (m_real_mana < 0.f) m_real_mana = 0.f;
}

void BattleSceneCharacter::setSpeedLeft(float sp) {
  if (sp >= 0)
    m_speed_left = sp;
  else
    m_speed_left = 0;
}

float BattleSceneCharacter::getSpeedLeft() { return m_speed_left; }

std::string BattleSceneCharacter::getName() { return m_name; }

// Расчёт урона с учётом защиты
void BattleSceneCharacter::TakeDamage(float raw_damage) {
  float final_damage = raw_damage - getRealDefence();

  if (final_damage < 1.f) final_damage = 1.f;

  setCurrentHP(getRealHP() - final_damage);
}

bool BattleSceneCharacter::isDead() { return m_real_health == 0.f; }

sf::Sprite& BattleSceneCharacter::getMiniSprite() { return m_mini_sprite; }

sf::Vector2f BattleSceneCharacter::getMiniSpritePosition() {
  return m_mini_sprite.getPosition();
}

void BattleSceneCharacter::setMiniSpritePosition(sf::Vector2f pos) {
  return m_mini_sprite.setPosition(pos);
}

void BattleSceneCharacter::setMainSpritePosition(sf::Vector2f new_pos) {
  m_sprite.setPosition(new_pos);
}

sf::Sprite& BattleSceneCharacter::getMainSprite() { return m_sprite; }

sf::Vector2f BattleSceneCharacter::getMainSpritePosition() {
  return m_sprite.getPosition();
}

std::vector<Skill*> BattleSceneCharacter::getSkills() { return m_skills; }
std::vector<Item*> BattleSceneCharacter::getItems() { return m_items; }

size_t BattleSceneCharacter::getConditionsCount() const {
  return m_conditions_array.size();
}

// Добавление предмета (если есть - увеличивает количество, если нет - добавляет
// новый)
void BattleSceneCharacter::AddItem(Item* item, int x) {
  if (item == nullptr) return;
  for (Item* it : m_items) {
    if (it != nullptr && it->getName() == item->getName()) {
      it->addCount(x);
      return;
    }
  }
  item->addCount(x);
  m_items.push_back(item);
}

// Добавление навыка (только уникальные)
void BattleSceneCharacter::AddSkill(Skill* skill) {
  if (skill == nullptr) return;
  for (Skill* skl : m_skills) {
    if (skl != nullptr && skl->getName() == skill->getName()) {
      return;
    }
  }

  m_skills.push_back(skill);
}

float BattleSceneCharacter::getHpDecrease() {
  float delta_hp = m_hp_decrese;
  m_hp_decrese = 0.f;
  return delta_hp;
}

float BattleSceneCharacter::getHpIncrease() {
  float delta_hp = m_hp_increase;
  m_hp_increase = 0.f;
  return delta_hp;
}
