#pragma once
#include <SFML/Graphics.hpp>

class Wall {
 private:
  sf::Sprite m_sprite;
  sf::Vector2f m_pos;
  std::string obj_type, obj_name;
  bool have_collision;

 public:
  virtual ~Wall();

  Wall(sf::Texture& texture, sf::Vector2f starting_pos, std::string obj_type,
       std::string obj_name, bool have_collision = true)
      : m_sprite(texture),
        m_pos(starting_pos),
        obj_type(obj_type),
        obj_name(obj_name),
        have_collision(have_collision) {
    setSpritePosition();
  };

  void setSprite(sf::Texture& texture);
  void setPosition(sf::Vector2f& pos);
  void setSpritePosition();
  std::string getType() const { return obj_type; }
  std::string getName() const { return obj_name; }
  bool getCollision() const { return have_collision; }

  sf::Vector2f getPosition() const;
  sf::Sprite& getSprite();
};