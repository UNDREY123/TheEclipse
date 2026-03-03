#include "Character.h"

Character::~Character(){}

void Character::setFramesCount(int frames_count) {
  m_frames_count = frames_count;
}

void Character::setPosition(sf::Vector2f& pos) {
	m_pos = pos;
}

void Character::Move(sf::Vector2f& velocity) {
	m_pos.x = m_pos.x + velocity.x;
	m_pos.y = m_pos.y + velocity.y;
}

void Character::setDirection(Direction direction) {
	m_direction = direction;
}

void Character::setVelocity(sf::Vector2f velocity) {
	m_velocity = velocity;
}

void Character::setSize(sf::Vector2f size) {
	m_size = size;
}

void Character::setHealth(float health) {
	m_health = health;
}

void Character::setHitboxPosition(sf::Vector2f& pos) {
	m_hitbox.setPosition(pos);
}

void Character::setSprite(sf::Texture& texture) {
	m_sprite.setTexture(texture);
}

void Character::setSpritePosition() {
	m_sprite.setPosition(m_pos);
}

void Character::setSize() {
	m_size = sf::Vector2f(m_sprite.getTextureRect().size);
}

int Character::getFramesCount() const {
  return m_frames_count;
}

float Character::getHP() const{
	return m_health;
}

float Character::getFriction() const {
	return m_friction;
}

float Character::getAcceleration() const {
	return m_acceleration;
}

float Character::getSpeed() const {
	return m_speed;
}

sf::Vector2f Character::getSize() const {
	return m_size;
}

sf::Vector2f Character::getPosition() const {
	return m_pos;
}

sf::Vector2f Character::getVelocity() const {
	return m_velocity;
}

sf::Sprite Character::getSprite() const {
	return m_sprite;
}

Direction Character::getDirection() const {
	return m_direction;
}

sf::RectangleShape Character::getHitbox() {
	return m_hitbox;
}

CollisionController* Character::getCollisionController() {
	return m_col_controller;
}
