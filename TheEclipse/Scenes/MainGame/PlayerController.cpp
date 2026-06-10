#include "PlayerController.h"
#include <iostream>

#include "Player.h"

PlayerController* PlayerController::controller = nullptr;

PlayerController::~PlayerController() { delete controller; }

PlayerController* PlayerController::getPlayerController() {
  if (!controller) {
    controller = new PlayerController();
  }

  return controller;
}

void PlayerController::controllPlayer(Player* player, float time) {
  sf::Vector2f velocity = player->getVelocity();

  float PLAYER_SPEED = player->getSpeedReal();

  float acceleration = player->getAcceleration();

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
    velocity.x -= acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::LEFT);

  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
    velocity.x += acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::RIGHT);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
    velocity.y -= acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::UP);

  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
    velocity.y += acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::DOWN);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) {
    player->setState(State::RUN);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
    std::vector<std::string> objects =
        player->checkInteraction(player->getCollisionController(), "enter");
    for (std::string obj : objects) {
      if (obj == "enter_1") {
        sf::Vector2f pos(408, 456);
        player->setPosition(pos);
        player->getScene()->ClearScene(player->getCollisionController(), player);
        player->getScene()->SecondScene(
            player->getWindow(), player->getCollisionController(), player);
        player->getScene()->UpdateScene(player->getCollisionController());
      }
      if (obj == "enter_2") {
        sf::Vector2f pos(936, 1032);
        player->setPosition(pos);
        player->getScene()->ClearScene(player->getCollisionController(),
                                       player);
        player->getScene()->StartScene(
            player->getWindow(), player->getCollisionController(), player);
        player->getScene()->UpdateScene(player->getCollisionController());
      }
    }
    std::cout << '\n';
  }

  if (velocity.x > PLAYER_SPEED) velocity.x = PLAYER_SPEED;
  if (velocity.x < -PLAYER_SPEED) velocity.x = -PLAYER_SPEED;
  if (velocity.y > PLAYER_SPEED) velocity.y = PLAYER_SPEED;
  if (velocity.y < -PLAYER_SPEED) velocity.y = -PLAYER_SPEED;

  if (std::abs(velocity.x) + std::abs(velocity.y) > PLAYER_SPEED) {
    velocity.x /= 1.05;
    velocity.y /= 1.05;
  }

  sf::Vector2f attempt = sf::Vector2f(0, velocity.y);
  player->Move(attempt);

  for (const std::pair<std::string, sf::FloatRect>& pair1 :
       player->getCollisionController()->getTypeHitBoxes("wall")) {
    if (player->getHitbox().getGlobalBounds().findIntersection(pair1.second)) {
      attempt = sf::Vector2f(0, -velocity.y * 3);
      player->Move(attempt);
      velocity.y = 0.f;
      break;
    }
  }

  attempt = sf::Vector2f(velocity.x, 0);
  player->Move(attempt);

  for (const std::pair<std::string, sf::FloatRect>& pair1 :
       player->getCollisionController()->getTypeHitBoxes("wall")) {
    if (player->getHitbox().getGlobalBounds().findIntersection(pair1.second)) {
      attempt = sf::Vector2f(-velocity.x * 3, 0);
      player->Move(attempt);
      velocity.x = 0.f;
      break;
    }
  }

  player->setVelocity(velocity * player->getFriction());

  if (std::abs(velocity.x) < 0.001f) velocity.x = 0;
  if (std::abs(velocity.y) < 0.001f) velocity.y = 0;
}