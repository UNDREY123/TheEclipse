#include "MainGame.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>

#include "../../NameSpaces/Textures.h"
#include "../../UIElements/Camera.h"
#include "CollisionController.h"
#include "Enemy.h"
#include "Player.h"
#include "Wall.h"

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

  Player* player = new Player(textures::player_textures_down[0], 5, sf::Vector2f(100, 100),
                 10, collisionController, "player", this, &window);

  AddDrawableNEW(&player->getSprite(), RenderLayer::UI);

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
  //std::array<std::array<int, 16>, 16> matrix = {
  //    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
  //     {0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0},
  //     {0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
  //     {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
  //     {0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};

  //for (int i = 0; i < 30; i++) {
  //  for (int j = 0; j < 30; j++) {
  //     if (i >= 10 && i < 10 + matrix.size() && j >= 10 &&
  //         j < 10 + matrix[0].size() && matrix[i - 10][j - 10])
  //     walls.push_back(new Wall(textures::floor_tile,
  //                              sf::Vector2f(0 + i * 48, 0 + j * 48),
  //         "floor", "floor-" + std::to_string(i) + "-" + std::to_string(j),
  //         false));
  //     else
  //       walls.push_back(new Wall(
  //           textures::dark_floor_tile, sf::Vector2f(0 + i * 48, 0 + j * 48),
  //     "floor", "dark_floor-" + std::to_string(i) + "-" + std::to_string(j),
  //     false));
  //  }
  //}
  walls.push_back(new Wall(textures::main_floor, sf::Vector2f(0.f, 0.f),
                           "floor", "main_floor_1", false));
  walls.push_back(new Wall(textures::wall_hor, sf::Vector2f(0.f, -48.f),
                           "wall", "wall_1"));
  walls.push_back(new Wall(textures::wall_hor, sf::Vector2f(0.f, 1920.f),
                           "wall", "wall_2"));
  walls.push_back(new Wall(textures::wall_ver, sf::Vector2f(-48.f, 0.f),
                           "wall", "wall_3"));
  walls.push_back(new Wall(textures::wall_ver, sf::Vector2f(1920.f, 0.f),
                           "wall", "wall_4"));
  walls.push_back(new Wall(textures::enter, sf::Vector2f(912.f, 1008.f),
                           "enter", "enter_1"));


  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(200, 400), 10, collisionController,
                              player, "enemy1", this, &window, 1, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(600, 900), 10, collisionController,
                              player, "enemy2", this, &window, 1, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(1200, 800), 10, collisionController,
                              player, "enemy3", this, &window, 2, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(1100, 1500), 10, collisionController,
                              player, "enemy4", this, &window, 3, 1));

}

void MainGame::SecondScene(sf::RenderWindow& window,
                          CollisionController* collisionController,
                          Player* player) {
  walls.push_back(new Wall(textures::dangeon_floor, sf::Vector2f(0.f, 0.f),
                           "floor", "dangeon_floor", false));
  walls.push_back(new Wall(textures::dangeon_border_up,
                           sf::Vector2f(0.f, -72.f), "wall",
                           "dangeon_border_up"));
  walls.push_back(new Wall(textures::dangeon_border_right,
                           sf::Vector2f(960.f, -72.f),
                           "wall", "dangeon_border_right"));
  walls.push_back(new Wall(textures::dangeon_border_down,
                           sf::Vector2f(0.f, 936.f), "wall",
                           "dangeon_border_down"));
  walls.push_back(new Wall(textures::dangeon_border_left,
                           sf::Vector2f(-48.f, -72.f),
                           "wall", "dangeon_border_left"));
  walls.push_back(new Wall(textures::enter, sf::Vector2f(384.f, 432.f),
                           "enter", "enter_2"));

    enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(180, 300), 10, collisionController,
                              player, "enemy1", this, &window, 2, 2));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(400, 600), 10, collisionController,
                              player, "enemy2", this, &window, 2, 2));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 1,
                              sf::Vector2f(900, 800), 10, collisionController,
                              player, "enemy3", this, &window, 3, 2));

}