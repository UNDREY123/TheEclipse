#pragma once
#include "../Scene.h"
#include "../../NameSpaces/Textures.h"
#include "../MainGame/Player.h"

class Player;

class RewardScene : public Scene {
private:
	float m_exp_reward;
	BattleScenePlayer* m_player;
	std::vector<Item*> m_reward;
	int m_enemies_count;
public:
	RewardScene(float exp, BattleScenePlayer* player, std::vector<Item*> reward, int count) : Scene("Главное меню"), m_exp_reward(exp), m_player(player), m_reward(reward), m_enemies_count(count){}

	void RewardSceneLoop(sf::RenderWindow& window);
};