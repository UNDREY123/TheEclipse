#include "MainGame.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <unordered_map>

#include "../Camera.h"
#include "../CollisionController.h"
#include "../Enemy.h"
#include "../Player.h"
#include "../Textures.h"
#include "../Wall.h"
#include "Scene.h"

void MainGame::GameLoop(sf::RenderWindow& window) {
  sf::Vector2u windowSize = window.getSize();

  sf::CircleShape shape(400.f);
  shape.setFillColor(sf::Color::White);

  AddDrawableNEW(&shape, RenderLayer::DECORATION);

  sf::RectangleShape shape1(sf::Vector2f(400.f, 400.f));
  shape1.setFillColor(sf::Color::White);
  AddDrawableNEW(&shape1, RenderLayer::DECORATION);

  sf::RectangleShape shape2(sf::Vector2f(400.f, 200.f));
  shape2.setFillColor(sf::Color::White);
  AddDrawableNEW(&shape2, RenderLayer::DECORATION);

  CollisionController* collisionController = new CollisionController();

  Player* player = new Player(textures::player_textures_down[0], 5,
                              sf::Vector2f(0, 0), 10, collisionController);
  AddDrawableNEW(&player->getSprite(), RenderLayer::UI);
  AddDrawableNEW(&player->getHitbox(), RenderLayer::UI);
  collisionController->addObject("player", "player",
                                 player->getHitbox().getGlobalBounds());
  getCameraPtr()->setPlayer(player);

  StartScene(window, collisionController, player);
  UpdateScene(collisionController);
  // ClearScene(collisionController, player); Раскоменть меня, если хочешь
  // пустую сцену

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
      SceneTransitionAnimationAfter(window,
                                    getCameraPtr()->getView().getCenter(), 1);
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
  SceneTransitionAnimationBefore(window, getCameraPtr()->getView().getCenter(),
                                 1);
  window.clear();
  window.setView(window.getDefaultView());
}

void MainGame::StartScene(sf::RenderWindow& window,
                          CollisionController* collisionController,
                          Player* player) {
  enemies.push_back(new Enemy(textures::player_textures_down[0], 5,
                              sf::Vector2f(600, -600), 10, collisionController,
                              player, "enemy1", this, &window, 3, 1));

  enemies.push_back(new Enemy(textures::player_textures_down[0], 5,
                              sf::Vector2f(-700, 700), 10, collisionController,
                              player, "enemy2", this, &window, 3, 2));

  enemies.push_back(new Enemy(textures::player_textures_down[0], 5,
                              sf::Vector2f(-600, -200), 10, collisionController,
                              player, "enemy3", this, &window, 3, 1));

  enemies.push_back(new Enemy(textures::player_textures_down[0], 5,
                              sf::Vector2f(-500, -200), 10, collisionController,
                              player, "enemy4", this, &window, 3, 1));

  walls.push_back(new Wall(textures::wall_400x400, sf::Vector2f(500.f, 500.f),
                           "wall", "wall1"));
  walls.push_back(new Wall(textures::wall_400x400, sf::Vector2f(-500.f, 500.f),
                           "wall", "wall2"));
}
