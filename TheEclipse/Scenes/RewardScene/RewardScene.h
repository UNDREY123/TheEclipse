#pragma once
#include "../../NameSpaces/Textures.h"
#include "../MainGame/Player.h"
#include "../Scene.h"

class Player;

// Сцена награды, открывающаяся после победы в бою
// Показывает полученный опыт, предметы и информацию о победе
class RewardScene : public Scene {
 private:
  float m_exp_reward;
  BattleScenePlayer* m_player;
  std::vector<Item*> m_reward;
  int m_enemies_count;

 public:
  RewardScene(float exp, BattleScenePlayer* player, std::vector<Item*> reward,
              int count)
      : Scene("Сцена награды"),
        m_exp_reward(exp),
        m_player(player),
        m_reward(reward),
        m_enemies_count(count) {}

  // Основной цикл сцены награды
  // Обрабатывает отображение награды и ожидание подтверждения от игрока
  void RewardSceneLoop(sf::RenderWindow& window);
};