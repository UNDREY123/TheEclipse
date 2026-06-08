#pragma once
#include <SFML/Graphics.hpp>
#include "BattleSceneCharacter.h";
#include "../../UIElements/Button.h";



class BattleSceneEnemy : public BattleSceneCharacter {

	sf::Sprite m_sprite;
	float m_exp_given;
	
public:

	BattleSceneEnemy(std::string name, std::string type, float max_health, float real_health,
		float max_mana, float real_mana, float base_attack, float base_speed, float speed_left,
		float base_defence, float base_agility, float base_crit_chance, float base_crit_dmg, int lvl, int exp,
		sf::Vector2f pos, sf::Texture& texture, sf::Texture& mini_texture) : BattleSceneCharacter(name, type, max_health, real_health,
			max_mana, real_mana, base_attack, base_speed, speed_left,
			base_defence, base_agility, base_crit_chance, base_crit_dmg, lvl,
			pos, mini_texture) , m_sprite(texture), m_exp_given(exp){

		m_sprite.setOrigin(sf::Vector2f(texture.getSize().x / 2, texture.getSize().y / 2));
		m_mini_sprite.setOrigin(sf::Vector2f(mini_texture.getSize().x / 2, mini_texture.getSize().y / 2));
		m_sprite.setPosition(m_pos);

	}

	void setMainSpritePosition(sf::Vector2f new_pos) {
		m_sprite.setPosition(new_pos);
	}

	sf::Sprite& getMainSprite() {
		return m_sprite;
	}

	const float getExp() { return m_exp_given; }
};