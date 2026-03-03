#include "Wall.h"

Wall::~Wall() {};

void Wall::setSprite(sf::Texture& texture) {
	m_sprite.setTexture(texture);
}

void Wall::setPosition(sf::Vector2f& pos) {
	m_pos = pos;
}

sf::Vector2f Wall::getPosition() const {
	return m_pos;
};

sf::Sprite Wall::getSprite() const {
	return m_sprite;
};

void Wall::setSpritePosition() {
	m_sprite.setPosition(m_pos);
}