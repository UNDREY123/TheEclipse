#pragma once
#include <string>
#include <unordered_map>

#include "Character.h"

class PlayerController;
class MainGame;

enum class State { IDLE, WALK, RUN };

class Player : public Character {
 private:
  int m_current_frame;
  float delta_time;
  float m_speed_real;
  State m_state = State::IDLE;
  PlayerController* m_controller;

 public:
  Player() = delete;

  Player(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
         float health, CollisionController* controller);
  ~Player();

  Direction m_last_state = Direction::DOWN;

  float getSpeedReal();

  void Update(float time) override;
  std::vector<std::string> checkInteraction(CollisionController* collisionCtrl,
                                            std::string targetType);

  void setState(State state);
  void setCurrentFrame(int current_frame);
  void setSpeedReal(float speed);

  int getCurrentFrame() const;
  State getState() const;
};