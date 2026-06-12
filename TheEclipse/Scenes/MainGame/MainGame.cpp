#include "MainGame.h"

#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

#include "../../NameSpaces/Textures.h"
#include "../../UIElements/Camera.h"
#include "CollisionController.h"
#include "Enemy.h"
#include "Player.h"
#include "Wall.h"

// Главный игровой цикл, управляющий состоянием игры, вводом и рендерингом
void MainGame::GameLoop(sf::RenderWindow& window) {
  sf::Vector2u windowSize = window.getSize();

  // Создаем менеджер для отслеживания физических коллизий
  CollisionController* collisionController = new CollisionController();

  // Инициализируем игрока (задаем стартовую текстуру, позицию (100,100), HP и
  // контроллер)
  Player* player =
      new Player(textures::player_textures_down[0], 5, sf::Vector2f(100, 100),
                 10, collisionController, "player", this, &window);

  // Регистрируем спрайт игрока в кастомной системе отрисовки слоев (на слое UI)
  AddDrawableNEW(&player->getSprite(), RenderLayer::UI);

  // Добавляем начальный хитбокс игрока в систему коллизий
  collisionController->addObject("player", "player",
                                 player->getHitbox().getGlobalBounds());

  // Привязываем камеру к объекту игрока для автоматического следования
  getCameraPtr()->setPlayer(player);

  // Загружаем стартовую локацию и регистрируем её объекты в менеджере коллизий
  StartScene(window, collisionController, player);
  UpdateScene(collisionController);

  float time;  // Переменная для дельты времени (шага физики)

  // Основной цикл окна игры
  while (window.isOpen() && !toClose) {
    time = getElapsedTime();  // Получаем время, прошедшее с предыдущего кадра

    // Опрос событий (используется современный синтаксис SFML 3.x с
    // std::optional)
    while (const std::optional event = window.pollEvent()) {
      // Обработка закрытия окна через системный крестик
      if (event->is<sf::Event::Closed>()) {
        toClose = true;
      }
      // Обработка нажатия клавиш
      if (const sf::Event::KeyPressed* key =
              event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
          toClose = true;  // Закрываем игру при нажатии Escape
        }
      }
    }

    // Обновляем логику, ввод и анимацию игрока
    player->Update(time);

    // Очищаем буфер кадра черным цветом перед новой отрисовкой
    window.clear(sf::Color::Black);

    // Обновляем позицию камеры (плавное следование за игроком) и применяем её к
    // окну
    getCameraPtr()->Update(time);
    window.setView(getCameraPtr()->getView());

    // Обновляем поведение и перемещение всех активных врагов на сцене
    UpdateEnemies();

    // Логика плавной анимации камеры ПОСЛЕ смены локации/телепортации
    // (например, эффект Zoom)
    if (isAfterAnimationNeeded) {
      m_camera->Update(0.f);
      window.setView(getCameraPtr()->getView());

      // Запускаем кастомный эффект перехода в точке центра экрана
      SceneTransitionAnimationAfter(window,
                                    getCameraPtr()->getView().getCenter(), 1);
      isAfterAnimationNeeded = false;
      m_camera->SetZoom(1.f);
      sf::Clock clock;

      // Цикл плавного зумирования камеры при входе на новую локацию
      while (!m_camera->isZoomDone()) {
        float time = clock.getElapsedTime().asMicroseconds();
        clock.restart();
        time /= 9000;  // Масштабирование дельты времени для плавности

        m_camera->Update(time);
        window.setView(m_camera->getView());
        window.clear();
        DrawWindowNEW(window);  // Отрисовка всех зарегистрированных объектов
        window.display();
      }
    }

    // Отрисовка текущего кадра и вывод его на экран
    DrawWindowNEW(window);
    window.display();
  }

  // Анимация плавного затухания экрана ПЕРЕД полным закрытием игры или выходом
  SceneTransitionAnimationBefore(window, getCameraPtr()->getView().getCenter(),
                                 1);
  window.clear();
  window.setView(
      window
          .getDefaultView());  // Сбрасываем камеру на стандартную перед выходом
}

// Инициализация первой (стартовой) игровой сцены: создание стен, пола,
// триггеров и врагов
void MainGame::StartScene(sf::RenderWindow& window,
                          CollisionController* collisionController,
                          Player* player) {
  // Спавним пол (без коллизии, false)
  walls.push_back(new Wall(textures::main_floor, sf::Vector2f(0.f, 0.f),
                           "floor", "main_floor_1", false));
  // Спавним невидимые/видимые границы карты (стены с коллизией)
  walls.push_back(
      new Wall(textures::wall_hor, sf::Vector2f(0.f, -48.f), "wall", "wall_1"));
  walls.push_back(new Wall(textures::wall_hor, sf::Vector2f(0.f, 1920.f),
                           "wall", "wall_2"));
  walls.push_back(
      new Wall(textures::wall_ver, sf::Vector2f(-48.f, 0.f), "wall", "wall_3"));
  walls.push_back(new Wall(textures::wall_ver, sf::Vector2f(1920.f, 0.f),
                           "wall", "wall_4"));

  // Создаем триггер перехода (дверь/телепорт) на вторую сцену
  walls.push_back(new Wall(textures::enter, sf::Vector2f(912.f, 1008.f),
                           "enter", "enter_1"));

  // Заселяем стартовую локацию врагами (слаймами) в разных координатах
  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(200, 400), 10, collisionController,
                              player, "enemy1", this, &window, 1, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(600, 900), 10, collisionController,
                              player, "enemy2", this, &window, 1, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(1200, 800), 10, collisionController,
                              player, "enemy3", this, &window, 2, 1));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(1100, 1500), 10, collisionController,
                              player, "enemy4", this, &window, 3, 1));
}

// Инициализация второй сцены (например, Данж / подземелье)
void MainGame::SecondScene(sf::RenderWindow& window,
                           CollisionController* collisionController,
                           Player* player) {
  // Задаем уникальную текстуру пола для подземелья
  walls.push_back(new Wall(textures::dangeon_floor, sf::Vector2f(0.f, 0.f),
                           "floor", "dangeon_floor", false));

  // Ограничиваем пространство данжа стенами по периметру
  walls.push_back(new Wall(textures::dangeon_border_up,
                           sf::Vector2f(0.f, -72.f), "wall",
                           "dangeon_border_up"));
  walls.push_back(new Wall(textures::dangeon_border_right,
                           sf::Vector2f(960.f, -72.f), "wall",
                           "dangeon_border_right"));
  walls.push_back(new Wall(textures::dangeon_border_down,
                           sf::Vector2f(0.f, 936.f), "wall",
                           "dangeon_border_down"));
  walls.push_back(new Wall(textures::dangeon_border_left,
                           sf::Vector2f(-48.f, -72.f), "wall",
                           "dangeon_border_left"));

  // Создаем триггер для возврата назад на стартовую локацию ("enter_2")
  walls.push_back(new Wall(textures::enter, sf::Vector2f(384.f, 432.f), "enter",
                           "enter_2"));

  // Спавним более сильных врагов или другую группу слаймов для этой локации
  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(180, 300), 10, collisionController,
                              player, "enemy1", this, &window, 2, 2));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(400, 600), 10, collisionController,
                              player, "enemy2", this, &window, 2, 2));

  enemies.push_back(new Enemy(textures::slime_textures_down[0], 4,
                              sf::Vector2f(900, 800), 10, collisionController,
                              player, "enemy3", this, &window, 3, 2));
}