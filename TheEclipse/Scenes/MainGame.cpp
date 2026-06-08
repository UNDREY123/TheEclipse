#include "MainGame.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <unordered_map>


#include "../CollisionController.h"
#include "../Player.h"
#include "../Textures.h"
#include "../Wall.h"
#include "../Enemy.h"
#include "Scene.h"
#include "../Camera.h"

void MainGame::GameLoop(sf::RenderWindow& window) {
  sf::Vector2u windowSize = window.getSize();

  sf::CircleShape shape(400.f);
  shape.setFillColor(sf::Color::White);

  AddDrawableNEW(&shape,RenderLayer::DECORATION);

  sf::RectangleShape shape1(sf::Vector2f(400.f, 400.f));
  shape1.setFillColor(sf::Color::White);
  AddDrawableNEW(&shape1, RenderLayer::DECORATION);

  sf::RectangleShape shape2(sf::Vector2f(400.f, 200.f));
  shape2.setFillColor(sf::Color::White);
  AddDrawableNEW(&shape2, RenderLayer::DECORATION);

  CollisionController* collisionController = new CollisionController();

  Player* player = new Player(textures::player_textures_down[0], 5,
                              sf::Vector2f(0, 0), 10, collisionController);





  Enemy* enemy = new Enemy(textures::player_textures_down[0], 5,
      sf::Vector2f(600, -600), 10, collisionController,player, "enemy1", this, &window, 3,1);



  Enemy* enemy2 = new Enemy(textures::player_textures_down[0], 5,
      sf::Vector2f(-700, 700), 10, collisionController, player, "enemy2", this, &window,3,2);


  Enemy* enemy3 = new Enemy(textures::player_textures_down[0], 5,
      sf::Vector2f(-600, -200), 10, collisionController, player, "enemy3", this, &window,3,1);




  AddEnemy(enemy);
  AddEnemy(enemy2);
  AddEnemy(enemy3);



  AddDrawableNEW(&player->getSprite(), RenderLayer::UI);
  AddDrawableNEW(&player->getHitbox(), RenderLayer::UI);

  Wall* wall1 = new Wall(textures::wall_400x400, sf::Vector2f(500.f, 500.f));
  Wall* wall2 = new Wall(textures::wall_400x400, sf::Vector2f(-500.f, 500.f));
  AddDrawableNEW(&wall1->getSprite(), RenderLayer::DECORATION);
  AddDrawableNEW(&wall2->getSprite(), RenderLayer::DECORATION);

  collisionController->addObject("wall", "wall1",
                                 wall1->getSprite().getGlobalBounds());
  collisionController->addObject("wall", "wall2",
                                 wall2->getSprite().getGlobalBounds());
  collisionController->addObject("player", "player",
      player->getHitbox().getGlobalBounds());

  getCameraPtr()->setPlayer(player);

  float time;

  while (window.isOpen() && !toClose) {
    time = getElapsedTime();

    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        toClose = true;
      }
      if (const sf::Event::KeyPressed* key =
              event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
          toClose = true;
        }
      }
    } 

    player->Update(time);
    window.clear(sf::Color::Black);
    getCameraPtr()->Update(time);
    window.setView(getCameraPtr()->getView());

    UpdateEnemies();

    if (player->getPosition().x <= 400 && player->getPosition().x >= 0 &&
        player->getPosition().y <= 200 && player->getPosition().y >= 0) {
      shape2.setFillColor(sf::Color(255, 255, 255, 100));
    } else {
      shape2.setFillColor(sf::Color(255, 255, 255, 255));
    }

    if (player->getState() == State::WALK &&
        player->getDirection() == Direction::RIGHT) {
    }
    if (isAfterAnimationNeeded) {
      m_camera->Update(0.f);
      window.setView(getCameraPtr()->getView());
      SceneTransitionAnimationAfter(window, getCameraPtr()->getView().getCenter(),1);
      isAfterAnimationNeeded = false;
      m_camera->SetZoom(1.f);
      sf::Clock clock;

      while (!m_camera->isZoomDone()) {
          float time = clock.getElapsedTime().asMicroseconds();
          clock.restart();
          time /= 9000;
          m_camera->Update(time);
          window.setView(m_camera->getView());
          window.clear();
          DrawWindowNEW(window);
          window.display();
      }

    }
    DrawWindowNEW(window);
    window.display();
  }
  SceneTransitionAnimationBefore(window, getCameraPtr()->getView().getCenter(), 1);
  window.clear();
  window.setView(window.getDefaultView());
}