#pragma once
#include <algorithm>
#include <iostream>
#include <map>
#include <optional>
#include <string>

#include "../Enemy.h"
#include "../UIElements/Button.h"
#include "../Wall.h"

enum class RenderLayer : size_t {
  BACKGROUND = 0,
  DECORATION,
  CHARACTERS,
  ENEMIES,
  EFFECTS,
  UI,
  COUNT
};

class Camera;

class Scene {
 protected:
  std::array<std::vector<sf::Drawable*>,
             static_cast<size_t>(RenderLayer::COUNT)>
      m_layers;

  std::string scene_name;
  std::vector<sf::Drawable*> drawables;
  std::vector<Enemy*> enemies;
  std::vector<Wall*> walls;
  sf::Clock m_clock;
  sf::Time m_previousTime = m_clock.getElapsedTime();
  Camera* m_camera;
  sf::Window* m_window;

 public:
  bool toClose = false;
  bool isAfterAnimationNeeded = false;

  std::vector<Button*> buttons;

  Scene(std::string name) : scene_name(name) {}

  std::string GetName();

  void AddDrawableNEW(sf::Drawable* drawable, RenderLayer layer);

  void ClearLayer(RenderLayer layer);
  void ClearAllLayers();

  void DrawWindowNEW(sf::RenderWindow& window);

  void DeleteDrawableNEW(sf::Drawable* drawable, RenderLayer layer);

  void AddDrawable(sf::Drawable* drawable);
  void AddEnemy(Enemy* enemy);
  void DeleteEnemy(Enemy* enemy);
  void DeleteDrawable(int i);
  void DeleteDrawable(sf::Drawable* to_del);
  void AddButton(const sf::Texture& texture_button_non_chosen,
                 const sf::Texture& texture_button_chosen,
                 const sf::Vector2f& start_pos, std::string new_name,
                 sf::String text1, const sf::Font& font1, sf::Color color1,
                 sf::Color color2, int s,
                 sf::Vector2f offset = sf::Vector2f(0, 0));

  void UpdateEnemies();

  Camera* getCameraPtr();

  void SceneTransitionAnimationBefore(sf::RenderWindow& window,
                                      sf::Vector2f pos = sf::Vector2f(0.f, 0.f),
                                      int is = 0);
  void SceneTransitionAnimationAfter(sf::RenderWindow& window,
                                     sf::Vector2f pos = sf::Vector2f(0.f, 0.f),
                                     int is = 0);
  void DrawWindow(sf::RenderWindow& window);

  float getElapsedTime() {
    // restart() сбрасывает часы и возвращает прошедшее время
    sf::Time deltaTime = m_clock.restart();

    // Преобразуем во float для сохранения точности
    float timeInMicroseconds = static_cast<float>(deltaTime.asMicroseconds());

    // Ограничение кадра
    if (timeInMicroseconds > 33333.f) {
      timeInMicroseconds = 33333.f;
    }

    // Возвращаем ваше игровое deltaTime
    return timeInMicroseconds / 300.f;
  }

  void UpdateScene(CollisionController* collisionController);

  void ClearScene(CollisionController* collisionController, Player* player);

  void setWindow(sf::Window* win) { m_window = win; }
};