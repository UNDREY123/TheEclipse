#include "Player.h"

#include "PlayerController.h"
#include "Textures.h"

Player::Player(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
               float health, CollisionController* controller)
    : Character(texture, frames_count, start_pos, health, controller) {
  setSize();
  setSprite(texture);
  m_controller = PlayerController::getPlayerController();
}

void Player::setSpeedReal(float speed) { m_speed_real = speed; };

float Player::getSpeedReal() { return m_speed_real; };

Player::~Player() {}

std::vector<std::string> Player::checkInteraction(
    CollisionController* collisionCtrl, std::string targetType) {
  std::vector<std::string> collidedNames;

  sf::FloatRect playerBounds = this->getSprite().getGlobalBounds();
  sf::Vector2f pos = playerBounds.position;
  sf::Vector2f size = {32.0f, 32.0f};

  Direction direction = getDirection();
  switch (direction) {
    case Direction::UP:
      pos.y -= size.y;
      break;
    case Direction::DOWN:
      pos.y += playerBounds.size.y;
      break;
    case Direction::LEFT:
      pos.x -= size.x;
      break;
    case Direction::RIGHT:
      pos.x += playerBounds.size.x;
      break;
  }

  sf::FloatRect sensorRect(pos, size);

  auto targetObjects = collisionCtrl->getTypeHitBoxes(targetType);

  for (const auto& [name, hitbox] : targetObjects) {
    if (sensorRect.findIntersection(hitbox)) {
      collidedNames.push_back(name);
    }
  }

  return collidedNames;
}

void Player::Update(float time) {
  m_state = State::IDLE;
  m_controller->controllPlayer(this, time);

  if (m_state == State::RUN) {
    setSpeedReal(getSpeed() * 2);
  } else if (m_state == State::WALK) {
    setSpeedReal(getSpeed());
  }
  switch (getDirection()) {
    case Direction::DOWN:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(textures::player_textures_down[0]);
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_down[m_current_frame]);
        }
      }
      break;
    case Direction::UP:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(textures::player_textures_up[0]);
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_up[m_current_frame]);
        }
      }
      break;
    case Direction::LEFT:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(textures::player_textures_left[0]);
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_left[m_current_frame]);
        }
      }
      break;
    case Direction::RIGHT:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(textures::player_textures_right[0]);
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_right[m_current_frame]);
        }
      }
      break;
    default:
      break;
  }

  setSpritePosition();
  sf::Vector2f pos = sf::Vector2f(Character::getPosition().x + 20,
                                  Character::getPosition().y + 10);
  setHitboxPosition(pos);
}

void Player::setState(State state) { m_state = state; }

void Player::setCurrentFrame(int current_frame) {
  m_current_frame = current_frame;
}

State Player::getState() const { return m_state; }

int Player::getCurrentFrame() const { return m_current_frame; }
