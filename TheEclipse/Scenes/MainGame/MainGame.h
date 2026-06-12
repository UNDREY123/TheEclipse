#pragma once
#include "../Scene.h"

class MainGame : public Scene {
 public:
  MainGame() : Scene("Затмение") {}
  void GameLoop(sf::RenderWindow& window);
  void StartScene(sf::RenderWindow& window,
                  CollisionController* collisionController, Player* player);
  void SecondScene(sf::RenderWindow& window,
                   CollisionController* collisionController, Player* player);
};