#include "CollisionController.h"

CollisionController::~CollisionController() {};

std::unordered_map<std::string, sf::FloatRect>
CollisionController::getTypeHitBoxes(std::string type) {
  return objectsList[type];
}

void CollisionController::addObject(std::string obj_type, std::string obj_name,
                                    sf::FloatRect obj_hitbox) {
  objectsList[obj_type][obj_name] = obj_hitbox;
}

void CollisionController::updateObject(std::string obj_type,
                                       std::string obj_name,
                                       sf::FloatRect obj_hitbox) {
  objectsList[obj_type][obj_name] = obj_hitbox;
}

void CollisionController::clear() { objectsList.clear(); }