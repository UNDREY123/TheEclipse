#include "PlayerController.h"

#include <iostream>

#include "Player.h"

// Инициализация статического указателя для реализации паттерна Singleton
PlayerController* PlayerController::controller = nullptr;

// Деструктор класса
PlayerController::~PlayerController() { delete controller; }

// Получение единственного экземпляра контроллера (Lazy Initialization)
PlayerController* PlayerController::getPlayerController() {
  if (!controller) {
    controller = new PlayerController();
  }

  return controller;
}

// Основной цикл обработки ввода и физики игрока
void PlayerController::controllPlayer(Player* player, float time) {
  // Получаем текущие физические параметры игрока
  sf::Vector2f velocity = player->getVelocity();
  float PLAYER_SPEED = player->getSpeedReal();
  float acceleration = player->getAcceleration();

  // Обработка движения по горизонтали (A - влево, D - вправо)
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
    velocity.x -= acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::LEFT);

  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
    velocity.x += acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::RIGHT);
  }

  // Обработка движения по вертикали (W - вверх, S - вниз)
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
    velocity.y -= acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::UP);

  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
    velocity.y += acceleration * time;
    player->setState(State::WALK);
    player->setDirection(Direction::DOWN);
  }

  // Активация состояния бега при зажатом Left Shift
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) {
    player->setState(State::RUN);
  }

  // Взаимодействие с объектами окружения по нажатию клавиши E
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
    // Проверяем триггеры перехода ("enter") в зоне видимости коллизий игрока
    std::vector<std::string> objects =
        player->checkInteraction(player->getCollisionController(), "enter");

    for (std::string obj : objects) {
      // Переход на вторую сцену (например, вход в здание)
      if (obj == "enter_1") {
        sf::Vector2f pos(408, 456);
        player->setPosition(pos);
        player->getScene()->ClearScene(player->getCollisionController(),
                                       player);
        player->getScene()->SecondScene(
            player->getWindow(), player->getCollisionController(), player);
        player->getScene()->UpdateScene(player->getCollisionController());
      }
      // Возврат на стартовую сцену (например, выход на улицу)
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

  // Ограничение максимальной скорости (Speed Limiting) по осям X и Y
  if (velocity.x > PLAYER_SPEED) velocity.x = PLAYER_SPEED;
  if (velocity.x < -PLAYER_SPEED) velocity.x = -PLAYER_SPEED;
  if (velocity.y > PLAYER_SPEED) velocity.y = PLAYER_SPEED;
  if (velocity.y < -PLAYER_SPEED) velocity.y = -PLAYER_SPEED;

  // Искусственное торможение при диагональном движении, чтобы избежать
  // превышения скорости
  if (std::abs(velocity.x) + std::abs(velocity.y) > PLAYER_SPEED) {
    velocity.x /= 1.05;
    velocity.y /= 1.05;
  }

  // Раздельный расчет коллизий: сначала перемещаем и проверяем ось Y
  sf::Vector2f attempt = sf::Vector2f(0, velocity.y);
  player->Move(attempt);

  // Перебор всех хитбоксов стен для обнаружения пересечений по вертикали
  for (const std::pair<std::string, sf::FloatRect>& pair1 :
       player->getCollisionController()->getTypeHitBoxes("wall")) {
    if (player->getHitbox().getGlobalBounds().findIntersection(pair1.second)) {
      // Откат движения назад при столкновении и обнуление вертикальной скорости
      attempt = sf::Vector2f(0, -velocity.y * 3);
      player->Move(attempt);
      velocity.y = 0.f;
      break;
    }
  }

  // Раздельный расчет коллизий: затем перемещаем и проверяем ось X
  attempt = sf::Vector2f(velocity.x, 0);
  player->Move(attempt);

  // Перебор всех хитбоксов стен для обнаружения пересечений по горизонтали
  for (const std::pair<std::string, sf::FloatRect>& pair1 :
       player->getCollisionController()->getTypeHitBoxes("wall")) {
    if (player->getHitbox().getGlobalBounds().findIntersection(pair1.second)) {
      // Откат движения назад при столкновении и обнуление горизонтальной
      // скорости
      attempt = sf::Vector2f(-velocity.x * 3, 0);
      player->Move(attempt);
      velocity.x = 0.f;
      break;
    }
  }

  // Применяем коэффициент трения для плавного замедления игрока
  player->setVelocity(velocity * player->getFriction());

  // Обнуляем микро-скорости, чтобы избежать бесконечного затухания
  if (std::abs(velocity.x) < 0.001f) velocity.x = 0;
  if (std::abs(velocity.y) < 0.001f) velocity.y = 0;
}