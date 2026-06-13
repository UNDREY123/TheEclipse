#pragma once
#include <SFML/Graphics.hpp>

#include "../Scenes/MainGame/Player.h"

class Camera {
 private:
  sf::Vector2f m_pos;
  sf::FloatRect m_view_size;
  sf::View view;
  Player* player = nullptr;

  float m_shake_timer = 0.f;
  float m_shake_intensity = 0.f;

  float m_target_zoom = 1.f;
  float m_current_zoom = 1.f;

 public:
  virtual ~Camera();

  Camera(Player* player);

  Camera();

  void setPosition(sf::Vector2f& pos);
  void setPlayer(Player* p) { player = p; };
  void Update(float time,
              sf::Vector2f windowSize = sf::Vector2f(1920.f, 1200.f));

  bool isZoomDone() {
    if (std::abs(m_target_zoom - m_current_zoom) < 0.005f) {
      m_current_zoom = m_target_zoom;
      return true;
    }
    return false;
  }

  sf::View getView();
  sf::Vector2f getPosition();

  void StartShake(float duration, float intensity);
  void SetZoom(float targetZoom);
};