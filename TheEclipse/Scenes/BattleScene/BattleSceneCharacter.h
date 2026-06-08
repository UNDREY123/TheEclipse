#pragma once
#include <SFML/Graphics.hpp>
#include "BattleSceneCondition.h";
#include "../../Skills.h"
#include "../../Items.h"

enum class BattleSceneEnemyType {
	SLIME,
	SKELETON,
	ZOMBIE
};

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

	int m_level = 1;

	sf::Vector2f m_pos = sf::Vector2f(0.f,0.f);

	sf::Sprite m_sprite;
	sf::Sprite m_mini_sprite;

	std::vector<Condition> m_conditions_array;

	std::vector<Skill*> m_skills;

	std::vector<Item*> m_items;


public:

	BattleSceneCharacter(sf::String name, std::string type, float max_health,	float real_health,
	float max_mana, float real_mana, float base_attack, float base_speed, float speed_left,
	float base_defence, float base_agility, float base_crit_chance, float base_crit_dmg, int lvl,
	sf::Vector2f pos, sf::Texture& texture, sf::Texture& mini_texture): m_sprite(texture), m_mini_sprite(mini_texture) {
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


		m_mini_sprite.setOrigin(sf::Vector2f(mini_texture.getSize().x / 2, mini_texture.getSize().y / 2));
	}

	virtual ~BattleSceneCharacter() = default;

	void AddCondition(const Condition& cond) {
		m_conditions_array.push_back(cond);
	}

	void UpdateConditions() {
		for (Condition& cond : m_conditions_array) {
			cond.update();			
		}
		m_conditions_array.erase(std::remove_if(m_conditions_array.begin(), m_conditions_array.end(), [](Condition& c) {return c.isExpired(); }), m_conditions_array.end());
	}

	void ApplyOverTimeEffects() {

		float total_HOT = 0.f;
		float total_DOT = 0.f;

		float total_mana_HOT = 0.f;
		float total_mana_DOT = 0.f;


		for (Condition& cond : m_conditions_array) {
			total_mana_HOT += cond.m_mana_hot_healing;
			total_mana_DOT += cond.m_mana_dot_damage;
			total_HOT += cond.m_hot_healing;
			total_DOT += cond.m_dot_damage;
		}
		if (total_DOT > 0.f) { 
			setCurrentHP(m_real_health - total_DOT); 
		}
		if(total_HOT > 0.f) setCurrentHP(m_real_health + total_HOT);

		if (total_mana_DOT > 0.f) setCurrentMana(m_real_mana - total_mana_DOT);
		if (total_mana_HOT > 0.f) setCurrentMana(m_real_mana + total_mana_HOT);
	}

	const float getRealSpeed() { 
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_speed_add;
			total_mult *= cond.m_speed_mult;
		}
		return m_base_speed * total_mult + total_add;
	}
	const float getRealMaxHP() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_health_add;
			total_mult *= cond.m_health_mult;
		}
		return m_max_health * total_mult + total_add;
	}

	const float getRealMaxMana() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_mana_add;
			total_mult *= cond.m_mana_mult;
		}
		return m_max_mana * total_mult + total_add;
	}

	const float getRealAttack() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_attack_add;
			total_mult *= cond.m_attack_mult;
		}
		return m_base_attack * total_mult + total_add;
	}

	const float getRealAgility() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_agility_add;
			total_mult *= cond.m_agility_mult;
		}
		return m_base_agility * total_mult + total_add;
	}

	const float getRealDefence() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_defence_add;
			total_mult *= cond.m_defence_mult;
		}
		return m_base_defence * total_mult + total_add;
	}

	const float getRealCritChance() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_crit_chance_add;
			total_mult *= cond.m_crit_chance_mult;
		}
		return m_base_crit_chance * total_mult + total_add;
	}

	const float getRealCritDMG() {
		float total_add = 0.f;
		float total_mult = 1.f;

		for (Condition cond : m_conditions_array) {
			total_add += cond.m_crit_dmg_add;
			total_mult *= cond.m_crit_dmg_mult;
		}
		return m_base_crit_dmg * total_mult + total_add;
	}

	const float getBaseSpeed() { return m_base_speed; }
	const float getBaseHP() { return m_max_health; }
	const float getBaseMana() { return m_max_mana; }
	const float getBaseAttack() { return m_base_attack; }
	const float getBaseAgility() { return m_base_agility; }
	const float getBaseDefence() { return m_base_defence; }

	const float getRealHP() { return m_real_health; }
	const float getRealMana() { return m_real_mana; }

	const float getBaseCritChance() { return m_base_crit_chance; }
	const float getBaseCritDMG() { return m_base_crit_dmg; }

	int getLVL() { return m_level; }

	void setCurrentHP(float HP) { 
		m_real_health = HP;
		if (m_real_health > getRealMaxHP()) m_real_health = getRealMaxHP();
		if (m_real_health < 0.f) m_real_health = 0.f;
	}

	void setCurrentMana(float mana) {
		m_real_mana = mana;
		if (m_real_mana > getRealMaxMana()) m_real_mana = getRealMaxMana();
		if (m_real_mana < 0.f) m_real_mana = 0.f;
	}

	void setSpeedLeft(float sp) {
		if (sp >= 0) m_speed_left = sp;
		else m_speed_left = 0;
	}

	float getSpeedLeft() {
		return m_speed_left;
	}

	std::string getName() { return m_name; }

	void TakeDamage(float raw_damage) {
		float final_damage = raw_damage - getRealDefence();

		if (final_damage < 1.f) final_damage = 1.f;

		setCurrentHP(getRealHP() - final_damage);
	}

	bool isDead() { return m_real_health == 0.f; }


	sf::Sprite& getMiniSprite() {
		return m_mini_sprite;
	}

	sf::Vector2f getMiniSpritePosition() {
		return m_mini_sprite.getPosition();
	}

	void setMiniSpritePosition(sf::Vector2f pos) {
		return m_mini_sprite.setPosition(pos);
	}

	void setMainSpritePosition(sf::Vector2f new_pos) {
		m_sprite.setPosition(new_pos);
	}

	sf::Sprite& getMainSprite() {
		return m_sprite;
	}

	sf::Vector2f getMainSpritePosition() {
		return m_mini_sprite.getPosition();
	}


	std::vector<Skill*> getSkills() { return m_skills; }
	std::vector<Item*> getItems() { return m_items; }

	size_t getConditionsCount() const {
		return m_conditions_array.size();
	}

	virtual void AddItem(Item* item, int x) {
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

	virtual void AddSkill(Skill* skill) {
		if (skill == nullptr) return;
		for (Skill* skl : m_skills) {
			if (skl != nullptr && skl->getName() == skill->getName()) {
				return;
			}
		}

		m_skills.push_back(skill);
	}	

};