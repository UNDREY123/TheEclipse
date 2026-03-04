#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

class Button {
private:
	sf::Sprite sprite;
	sf::Texture texture_non_chosen;
	sf::Texture texture_chosen;
	sf::FloatRect bounds;
	std::string name;
	bool isChosen = false;
public:
	Button(sf::Texture texture_button_non_chosen, sf::Texture texture_button_chosen, sf::Vector2f start_pos, std::string new_name) : sprite(texture_button_non_chosen){
		texture_non_chosen = texture_button_non_chosen;
		texture_chosen = texture_button_chosen;
		sprite.setPosition(start_pos);
		sprite.setTexture(texture_non_chosen);
		name = new_name;
		bounds = sprite.getGlobalBounds();
	}

	bool IsCursorCollision(sf::Vector2f cursor_pos);
	bool GetIsChosen();

	sf::Sprite& GetSprite();
	std::string GetName();

	std::function<void()> onClick;


	void SetChosen();
	void SetNonChosen();

};