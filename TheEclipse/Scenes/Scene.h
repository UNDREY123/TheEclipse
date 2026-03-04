#pragma once
#include <string>
#include "../UIElements/Button.h"

class Scene {
private:
	std::string scene_name;	
public:
	bool toClose = false;
	std::vector<Button*> buttons;
	Scene(std::string name) : scene_name(name) {}
	std::string GetName();
	void AddButton(sf::Texture texture_button_non_chosen, sf::Texture texture_button_chosen, sf::Vector2f start_pos, std::string new_name);

};