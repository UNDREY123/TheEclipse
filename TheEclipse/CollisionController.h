#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class CollisionController {
 private:
  std::unordered_map<std::string,
                     std::unordered_map<std::string, sf::FloatRect>>
      objectsList;

 public:
  virtual ~CollisionController();
  std::unordered_map<std::string, sf::FloatRect> getTypeHitBoxes(
      std::string type);
  void addObject(std::string obj_type, std::string obj_name,
                 sf::FloatRect obj_hitbox);
  void updateObject(std::string obj_type, std::string obj_name,
                    sf::FloatRect obj_hitbox);
  void clear();
};
