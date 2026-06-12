#pragma once
#include <SFML/Graphics.hpp>

#include "CollisionController.h"

enum class Direction : char { UP, DOWN, LEFT, RIGHT };

class Character {
 private:
  std::string m_name;
  int m_frames_count;
  float m_health;
  float m_speed = 0.10f;
  float m_acceleration = m_speed / 10;
  float m_friction = 0.98f;
  float m_speed_real = m_speed;
  sf::Vector2f m_size;
  sf::Vector2f m_pos;
  sf::Vector2f m_velocity{0.f, 0.f};
  sf::Sprite m_sprite;
  sf::RectangleShape m_hitbox;
  Direction m_direction = Direction::DOWN;
  CollisionController* m_col_controller = nullptr;

 public:
  Character(sf::Texture& texture, int frames_count, sf::Vector2f starting_pos,
            float health, CollisionController* controller, std::string name)
      : m_sprite(texture),
        m_pos(starting_pos),
        m_health(health),
        m_col_controller(controller),
        m_frames_count(frames_count),
        m_name(name) {
    m_hitbox.setSize(
        sf::Vector2f(texture.getSize().x - 40, texture.getSize().y - 10));
    m_hitbox.setFillColor(sf::Color(255, 255, 0, 50));
    m_sprite.setOrigin(sf::Vector2f(m_sprite.getLocalBounds().size.x / 2.0,
                                    m_sprite.getLocalBounds().size.y / 2.0));
    m_hitbox.setOrigin(
        sf::Vector2f(m_hitbox.getSize().x / 2.0, m_hitbox.getSize().y / 2.0));
    m_hitbox.setPosition(m_sprite.getPosition());
  };
  virtual ~Character();

  virtual void Update(float time) = 0;

  void setFramesCount(int frames_count);
  void setSpeedReal(float speed) { m_speed_real = speed; };
  void setPosition(sf::Vector2f& pos);
  void setDirection(Direction direction);
  void setSize(sf::Vector2f size);
  void setVelocity(sf::Vector2f velocity);
  void setHealth(float health);
  void setSize();
  void setSpeed(int new_speed) { m_speed = new_speed; };
  void setSprite(sf::Texture& texture);
  void setSpritePosition();
  void setHitboxPosition(sf::Vector2f& pos);

  void Move(sf::Vector2f& velocity);

  int getFramesCount() const;
  float getHP() const;
  float getSpeed() const;
  float getFriction() const;
  float getAcceleration() const;
  float getSpeedReal() { return m_speed_real; }
  std::string getName() { return m_name; }
  sf::Vector2f getSize() const;
  sf::Vector2f getPosition() const;
  sf::Vector2f getVelocity() const;
  sf::Sprite& getSprite();
  Direction getDirection() const;
  sf::RectangleShape& getHitbox();
  CollisionController* getCollisionController();
};