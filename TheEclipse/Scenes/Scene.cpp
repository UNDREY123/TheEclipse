#include "Scene.h"

#include "../NameSpaces/Textures.h"
#include "../UIElements/Camera.h"

// Возвращает ссылку на текстуру по текстовому идентификатору
sf::Texture& Scene::get_texture_by_name(std::string name) {
  if (name == "enemy_start")
    return textures::player_textures_down[0];
  else if (name == "wall")
    return textures::wall_400x400;
  else
    // Защита от передачи некорректного имени текстуры
    throw std::invalid_argument("Unknow texture: \"" + name + "\"");
}

// Геттер названия текущей сцены
std::string Scene::GetName() { return scene_name; }

// Фабричный метод динамического создания кнопки и её регистрации в системе
// отрисовки
void Scene::AddButton(const sf::Texture& texture_button_non_chosen,
                      const sf::Texture& texture_button_chosen,
                      const sf::Vector2f& start_pos, std::string new_name,
                      sf::String text1, const sf::Font& font1, sf::Color color1,
                      sf::Color color2, int s, sf::Vector2f offset) {
  // Выделяем память под новую кнопку
  Button* new_button =
      new Button(texture_button_non_chosen, texture_button_chosen, start_pos,
                 new_name, text1, font1, color1, color2, s, offset);

  buttons.push_back(new_button);  // Сохраняем указатель в контейнер сцены

  // Добавляем графические компоненты кнопки (спрайт и текст) на слой UI
  AddDrawableNEW(&new_button->GetSprite(), RenderLayer::UI);
  AddDrawableNEW(&new_button->GetText(), RenderLayer::UI);
}

// Регистрация графического спрайта врага на соответствующем слое отрисовки
void Scene::AddEnemy(Enemy* enemy) {
  AddDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);
}

// Ежекадровое обновление логики врагов и безопасное удаление погибших (HP == 0)
void Scene::UpdateEnemies() {
  float time = getElapsedTime();

  // Используем безопасный итератор для удаления элементов из вектора во время
  // цикла
  for (std::vector<Enemy*>::iterator it = enemies.begin();
       it != enemies.end();) {
    Enemy* enemy = *it;

    enemy->Update(time);  // Обновляем ИИ и физику конкретного врага

    if (enemy->getHP() == 0) {
      // Если враг погиб: убираем его спрайт из графического конвейера
      DeleteDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);

      delete enemy;  // Освобождаем выделенную динамическую память
      it = enemies.erase(
          it);  // Удаляем указатель из вектора и сдвигаем итератор
    } else {
      ++it;  // Переходим к следующему врагу, если этот жив
    }
  }
}

// Анимация «закрытия» экрана черным кругом ПЕРЕД переходом на другую локацию
void Scene::SceneTransitionAnimationBefore(sf::RenderWindow& window,
                                           sf::Vector2f pos, int is) {
  sf::Vector2u windowSize = window.getSize();
  std::cout << pos.x << "  -  " << pos.y << "\n";

  float radius =
      windowSize.x;  // Радиус круга равен ширине окна для полного перекрытия

  sf::CircleShape shape(radius);
  shape.setFillColor(sf::Color::Black);
  shape.setOrigin(
      sf::Vector2f(radius, radius));  // Смещаем ориджин в центр круга

  // Позиционируем круг снизу экрана в зависимости от флага локальных координат
  // (is)
  if (is == 0)
    shape.setPosition(
        sf::Vector2f(windowSize.x / 2, windowSize.y + windowSize.y * 2));
  else
    shape.setPosition(sf::Vector2f(pos.x, pos.y + windowSize.y * 2));

  shape.setOutlineThickness(20.f);
  sf::Color darkOrange(180, 90, 0);
  shape.setOutlineColor(darkOrange);  // Оранжевая каемка шторки

  float speed = .75f;
  sf::Clock clock;

  // Блокирующий цикл анимации: поднимаем круг вверх, пока он не перекроет экран
  while (shape.getPosition().y > 0) {
    float time = clock.getElapsedTime().asMicroseconds();
    clock.restart();
    time /= 300;

    window.clear();
    // Двигаем круг вверх по оси Y
    shape.setPosition(sf::Vector2f(shape.getPosition().x,
                                   shape.getPosition().y - time * speed));
    DrawWindowNEW(window);  // Отрисовываем мир позади круга
    window.draw(shape);     // Рисуем перекрывающую шторку
    window.display();
  }
}

// Анимация «открытия» экрана черным кругом ПОСЛЕ перехода на новую локацию
void Scene::SceneTransitionAnimationAfter(sf::RenderWindow& window,
                                          sf::Vector2f pos, int is) {
  sf::Vector2u windowSize = window.getSize();
  std::cout << pos.x << "  -  " << pos.y << "\n";
  float radius = windowSize.x;

  sf::CircleShape shape(radius);
  shape.setFillColor(sf::Color::Black);
  shape.setOrigin(sf::Vector2f(radius, radius));

  // Устанавливаем начальную позицию круга, закрывающего экран
  if (is == 0)
    shape.setPosition(sf::Vector2f(windowSize.x / 2, 0));
  else
    shape.setPosition(sf::Vector2f(pos.x, pos.y + windowSize.y / 2));

  shape.setOutlineThickness(20.f);
  sf::Color darkOrange(180, 90, 0);
  shape.setOutlineColor(darkOrange);

  float speed = .75f;
  sf::Clock clock;
  int y_stopper = -1 * windowSize.y;

  // Блокирующий цикл анимации: продолжаем уводить круг вверх за пределы
  // видимости
  while (shape.getPosition().y > y_stopper * 3) {
    float time = clock.getElapsedTime().asMicroseconds();
    clock.restart();
    time /= 300;
    window.clear();
    DrawWindowNEW(window);  // Отрисовываем уже новую сцену
    shape.setPosition(sf::Vector2f(shape.getPosition().x,
                                   shape.getPosition().y - time * speed));
    window.draw(shape);  // Отрисовываем уходящий круг поверх мира
    window.display();
  }
}

// Ленивая инициализация (Lazy Initialization) и получение указателя на камеру
// сцены
Camera* Scene::getCameraPtr() {
  if (!m_camera) {
    m_camera = new Camera();
  }
  return m_camera;
}

// Добавление графического объекта в вектор конкретного слоя отрисовки
void Scene::AddDrawableNEW(sf::Drawable* drawable, RenderLayer layer) {
  if (drawable == nullptr) return;

  size_t layerIndex = static_cast<size_t>(layer);
  m_layers[layerIndex].push_back(drawable);
}

// Поиск и удаление графического объекта из указанного слоя отрисовки (идиома
// erase-remove)
void Scene::DeleteDrawableNEW(sf::Drawable* drawable, RenderLayer layer) {
  if (drawable == nullptr) return;

  size_t layerIndex = static_cast<size_t>(layer);
  if (layerIndex >= m_layers.size()) return;

  m_layers[layerIndex].erase(std::remove(m_layers[layerIndex].begin(),
                                         m_layers[layerIndex].end(), drawable),
                             m_layers[layerIndex].end());
}

// Полная очистка указанного графического слоя
void Scene::ClearLayer(RenderLayer layer) {
  m_layers[static_cast<size_t>(layer)].clear();
}

// Полная очистка абсолютно всех графических слоев сцены
void Scene::ClearAllLayers() {
  for (auto& layerVec : m_layers) {
    layerVec.clear();
  }
}

// Отрисовка всех слоев по порядку индексов (обеспечивает правильный порядок
// наложения спрайтов)
void Scene::DrawWindowNEW(sf::RenderWindow& window) {
  for (size_t i = 0; i < static_cast<size_t>(RenderLayer::COUNT); ++i) {
    for (sf::Drawable* drawable : m_layers[i]) {
      if (drawable != nullptr) {
        window.draw(*drawable);  // Вызов стандартного метода отрисовки SFML
      }
    }
  }
}

// Активация сцены: массовая регистрация добавленных врагов и стен в графику и
// коллизии
void Scene::UpdateScene(CollisionController* collisionController) {
  for (auto enemy : enemies)
    AddEnemy(enemy);  // Отправляем врагов на слой ENEMIES
  for (auto wall : walls) {
    AddDrawableNEW(
        &wall->getSprite(),
        RenderLayer::DECORATION);  // Стены и пол — на слой DECORATION

    // Если у объекта включена физическая коллизия — регистрируем его хитбокс
    if (wall->getCollision())
      collisionController->addObject(wall->getType(), wall->getName(),
                                     wall->getSprite().getGlobalBounds());
  }
}

// Полная очистка сцены при деинициализации локации (предотвращает утечки
// памяти)
void Scene::ClearScene(CollisionController* collisionController,
                       Player* player) {
  // 1. Полностью удаляем всех врагов текущей сцены из памяти и графики
  for (std::vector<Enemy*>::iterator it = enemies.begin();
       it != enemies.end();) {
    Enemy* enemy = *it;
    DeleteDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);
    DeleteDrawableNEW(&enemy->getDetectionRange(), RenderLayer::UI);
    DeleteDrawableNEW(&enemy->getHitbox(), RenderLayer::UI);
    delete enemy;
    it = enemies.erase(it);
  }

  // 2. Сбрасываем менеджер коллизий и заново регистрируем в нем только игрока
  collisionController->clear();
  collisionController->addObject("player", "player",
                                 player->getHitbox().getGlobalBounds());

  // 3. Отвязываем спрайты стен от рендеринга и полностью очищаем вектор стен
  for (auto wall : walls)
    DeleteDrawableNEW(&wall->getSprite(), RenderLayer::DECORATION);
  walls.clear();
}