#include "Button.h"

bool Button::IsCursorCollision(sf::Vector2f cursor_pos) {
	return bounds.contains(cursor_pos);

}

sf::Sprite& Button::GetSprite() {
	return sprite;
}

std::string Button::GetName() {
	return name;
}

void Button::SetChosen() {
	if (!isChosen) { 
		sprite.setTexture(texture_chosen); 
		isChosen = true;
	}
}
void Button::SetNonChosen() {
	if (isChosen) {
		sprite.setTexture(texture_non_chosen);
		isChosen = false;
	}
}

bool Button::GetIsChosen() {
	return isChosen;
}