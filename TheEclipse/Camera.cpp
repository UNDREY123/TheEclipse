#include "Camera.h"

Camera::~Camera() {};

void Camera::setPosition(sf::Vector2f& pos) {
	view.setCenter(pos);
}

sf::View Camera::getView() {
	return view;
}

Camera::Camera(Player* outer_player) {
	view = sf::View(sf::FloatRect({ 0.f, 0.f }, { 1920.f, 1200.f }));
	view.setCenter(outer_player->getPosition());
	player = outer_player;
}
void Camera::Update(float time) {
	if (std::abs(player->getPosition().x - view.getCenter().x) > 100) {
		view.setCenter(sf::Vector2f(view.getCenter().x + (player->getPosition().x - view.getCenter().x)/100, view.getCenter().y));
	}
	if (std::abs(player->getPosition().y - view.getCenter().y) > 100) {
		view.setCenter(sf::Vector2f(view.getCenter().x, view.getCenter().y + (player->getPosition().y - view.getCenter().y) / 100));
	}
}

sf::Vector2f Camera::getPosition() {
	return m_pos;
}