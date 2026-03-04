#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"

class Camera {
private:
	sf::Vector2f m_pos;
	sf::FloatRect m_view_size;
	sf::View view;
	Player* player = nullptr;

public:
	virtual ~Camera();

	Camera(Player* player);

	void setPosition(sf::Vector2f& pos);	
	void Update(float time);

	sf::View getView();
	sf::Vector2f getPosition();
};