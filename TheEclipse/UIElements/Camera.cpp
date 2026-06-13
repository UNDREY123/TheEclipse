#include "Camera.h"

Camera::~Camera() {};

void Camera::setPosition(sf::Vector2f& pos) { view.setCenter(pos); }

sf::View Camera::getView() { return view; }

Camera::Camera(Player* outer_player) {
  view = sf::View(sf::FloatRect({0.f, 0.f}, {1920.f, 1200.f}));
  view.setCenter(outer_player->getPosition());
  player = outer_player;
}

Camera::Camera() {
  view = sf::View(sf::FloatRect({0.f, 0.f}, {1920.f, 1200.f}));
  view.setCenter(sf::Vector2f(0.f, 0.f));
}
void Camera::Update(float time, sf::Vector2f windowSize) {
  if (player) {
    if (std::abs(player->getPosition().x - view.getCenter().x) > 100) {
      view.setCenter(
          sf::Vector2f(view.getCenter().x +
                           (player->getPosition().x - view.getCenter().x) / 100,
                       view.getCenter().y));
    }
    if (std::abs(player->getPosition().y - view.getCenter().y) > 100) {
      view.setCenter(sf::Vector2f(
          view.getCenter().x,
          view.getCenter().y +
              (player->getPosition().y - view.getCenter().y) / 100));
    }
  }

  float zoomSpeed = 0.05f * time;
  if (std::abs(m_current_zoom - m_target_zoom) > 0.001f) {
    m_current_zoom += (m_target_zoom - m_current_zoom) * zoomSpeed;

    view.setSize(sf::Vector2f(windowSize.x * m_current_zoom,
                              windowSize.y * m_current_zoom));
  }

  if (m_shake_timer > 0.f) {
    m_shake_timer -= time;

    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> dist(-1.f, 1.f);

    float offsetX = dist(rng) * m_shake_intensity;
    float offsetY = dist(rng) * m_shake_intensity;

    view.move(sf::Vector2f(offsetX, offsetY));

    m_shake_intensity *= 0.9f;
  }
}

sf::Vector2f Camera::getPosition() { return m_pos; }

void Camera::StartShake(float duration, float intensity) {
  m_shake_timer = duration;
  m_shake_intensity = intensity;
}
void Camera::SetZoom(float targetZoom) { m_target_zoom = targetZoom; }