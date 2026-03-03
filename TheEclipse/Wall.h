#pragma once
#include <SFML/Graphics.hpp>

class Wall {
private:
	sf::Sprite m_sprite;
	sf::Vector2f m_pos;

public:
	virtual ~Wall();

	Wall(sf::Texture& texture, sf::Vector2f starting_pos) : m_sprite(texture), m_pos(starting_pos) { setSpritePosition(); };

	void setSprite(sf::Texture& texture);
	void setPosition(sf::Vector2f& pos);
	void setSpritePosition();

	sf::Vector2f getPosition() const;
	sf::Sprite getSprite() const;
	
};