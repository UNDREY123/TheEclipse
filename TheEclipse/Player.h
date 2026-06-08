#pragma once
#include <string>
#include <unordered_map>

#include "Scenes/Scene.h"
#include "Character.h"
#include "Scenes/BattleScene/BattleScenePlayer.h"

class PlayerController;
class MainGame;

enum class State { IDLE, WALK, RUN };

class Player : public Character {
 private:

  
  int m_current_frame;
  float delta_time;
  State m_state = State::IDLE;
  PlayerController* m_controller;
  BattleScenePlayer* m_battle_player;


 public:
  Player() = delete;

  Player(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
      float health, CollisionController* controller, std::string name = "player");
  ~Player();

  Direction m_last_state = Direction::DOWN;


  void Update(float time) override;
  std::vector<std::string> checkInteraction(CollisionController* collisionCtrl,
                                            std::string targetType);

  void setState(State state);
  void setCurrentFrame(int current_frame);

  int getCurrentFrame() const;
  State getState() const;

  BattleScenePlayer* getPlayerPtr() { return m_battle_player; }
};