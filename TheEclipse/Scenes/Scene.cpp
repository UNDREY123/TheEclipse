#include "Scene.h"

#include "../Camera.h"

std::string Scene::GetName() { return scene_name; }

void Scene::AddButton(const sf::Texture& texture_button_non_chosen,
                      const sf::Texture& texture_button_chosen,
                      const sf::Vector2f& start_pos, std::string new_name,
                      sf::String text1, const sf::Font& font1, sf::Color color1,
                      sf::Color color2, int s, sf::Vector2f offset) {
  Button* new_button =
      new Button(texture_button_non_chosen, texture_button_chosen, start_pos,
                 new_name, text1, font1, color1, color2, s, offset);

  buttons.push_back(new_button);

  AddDrawableNEW(&new_button->GetSprite(), RenderLayer::UI);
  AddDrawableNEW(&new_button->GetText(), RenderLayer::UI);
}

void Scene::AddDrawable(sf::Drawable* drawable) {
  drawables.push_back(drawable);
}

void Scene::AddEnemy(Enemy* enemy) {
  AddDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);
  AddDrawableNEW(&enemy->getDetectionRange(), RenderLayer::UI);
  AddDrawableNEW(&enemy->getHitbox(), RenderLayer::UI);
}

void Scene::UpdateEnemies() {
  float time = getElapsedTime();

  for (std::vector<Enemy*>::iterator it = enemies.begin();
       it != enemies.end();) {
    Enemy* enemy = *it;

    enemy->Update(time);

    if (enemy->getHP() == 0) {
      DeleteDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);
      DeleteDrawableNEW(&enemy->getDetectionRange(), RenderLayer::UI);
      DeleteDrawableNEW(&enemy->getHitbox(), RenderLayer::UI);

      delete enemy;

      it = enemies.erase(it);
    } else {
      ++it;
    }
  }
}

void Scene::SceneTransitionAnimationBefore(sf::RenderWindow& window,
                                           sf::Vector2f pos, int is) {
  sf::Vector2u windowSize = window.getSize();
  std::cout << pos.x << "  -  " << pos.y << "\n";

  float radius = windowSize.x;

  sf::CircleShape shape(radius);
  shape.setFillColor(sf::Color::Black);
  shape.setOrigin(sf::Vector2f(radius, radius));
  if (is == 0)
    shape.setPosition(
        sf::Vector2f(windowSize.x / 2, windowSize.y + windowSize.y * 2));
  else
    shape.setPosition(sf::Vector2f(pos.x, pos.y + windowSize.y * 2));
  shape.setOutlineThickness(20.f);

  sf::Color darkOrange(180, 90, 0);
  shape.setOutlineColor(darkOrange);

  float speed = .75f;
  sf::Clock clock;

  while (shape.getPosition().y > 0) {
    float time = clock.getElapsedTime().asMicroseconds();
    clock.restart();
    time /= 300;

    window.clear();
    shape.setPosition(sf::Vector2f(shape.getPosition().x,
                                   shape.getPosition().y - time * speed));
    DrawWindowNEW(window);
    window.draw(shape);
    window.display();
  }
}

void Scene::SceneTransitionAnimationAfter(sf::RenderWindow& window,
                                          sf::Vector2f pos, int is) {
  sf::Vector2u windowSize = window.getSize();
  std::cout << pos.x << "  -  " << pos.y << "\n";
  float radius = windowSize.x;

  sf::CircleShape shape(radius);
  shape.setFillColor(sf::Color::Black);
  shape.setOrigin(sf::Vector2f(radius, radius));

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
  while (shape.getPosition().y > y_stopper * 3) {
    float time = clock.getElapsedTime().asMicroseconds();
    clock.restart();
    time /= 300;
    window.clear();
    DrawWindowNEW(window);
    shape.setPosition(sf::Vector2f(shape.getPosition().x,
                                   shape.getPosition().y - time * speed));
    window.draw(shape);
    window.display();
  }
}

void Scene::DrawWindow(sf::RenderWindow& window) {
  for (sf::Drawable* tmp : drawables) {
    window.draw(*tmp);
  }
  window.display();
}

void Scene::UpdateScene(CollisionController* collisionController) {
  for (auto enemy : enemies) AddEnemy(enemy);
  for (auto wall : walls) {
    AddDrawableNEW(&wall->getSprite(), RenderLayer::DECORATION);
    if (wall->getCollision())
      collisionController->addObject(wall->getType(), wall->getName(),
                                     wall->getSprite().getGlobalBounds());
  }
}

void Scene::ClearScene(CollisionController* collisionController,
                       Player* player) {
  for (std::vector<Enemy*>::iterator it = enemies.begin();
       it != enemies.end();) {
    Enemy* enemy = *it;
    DeleteDrawableNEW(&enemy->getSprite(), RenderLayer::ENEMIES);
    DeleteDrawableNEW(&enemy->getDetectionRange(), RenderLayer::UI);
    DeleteDrawableNEW(&enemy->getHitbox(), RenderLayer::UI);
    delete enemy;
    it = enemies.erase(it);
  }
  collisionController->clear();
  collisionController->addObject("player", "player",
                                 player->getHitbox().getGlobalBounds());
  for (auto wall : walls)
    DeleteDrawableNEW(&wall->getSprite(), RenderLayer::DECORATION);
}

void Scene::DeleteDrawable(int i) {
  if (i >= 0 && i < drawables.size()) {
    drawables.erase(drawables.begin() + i);
  }
}

void Scene::DeleteDrawable(sf::Drawable* to_del) {
  drawables.erase(std::remove(drawables.begin(), drawables.end(), to_del),
                  drawables.end());
}

Camera* Scene::getCameraPtr() {
  if (!m_camera) {
    m_camera = new Camera();
  }
  return m_camera;
}

void Scene::AddDrawableNEW(sf::Drawable* drawable, RenderLayer layer) {
  if (drawable == nullptr) return;

  size_t layerIndex = static_cast<size_t>(layer);
  m_layers[layerIndex].push_back(drawable);
}

void Scene::DeleteDrawableNEW(sf::Drawable* drawable, RenderLayer layer) {
  if (drawable == nullptr) return;

  size_t layerIndex = static_cast<size_t>(layer);

  if (layerIndex >= m_layers.size()) return;

  m_layers[layerIndex].erase(std::remove(m_layers[layerIndex].begin(),
                                         m_layers[layerIndex].end(), drawable),
                             m_layers[layerIndex].end());
}

void Scene::ClearLayer(RenderLayer layer) {
  m_layers[static_cast<size_t>(layer)].clear();
}

void Scene::ClearAllLayers() {
  for (auto& layerVec : m_layers) {
    layerVec.clear();
  }
}

void Scene::DrawWindowNEW(sf::RenderWindow& window) {
  for (size_t i = 0; i < static_cast<size_t>(RenderLayer::COUNT); ++i) {
    for (sf::Drawable* drawable : m_layers[i]) {
      if (drawable != nullptr) {
        window.draw(*drawable);
      }
    }
  }
}