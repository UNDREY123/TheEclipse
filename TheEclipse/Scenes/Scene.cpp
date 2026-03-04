#include "Scene.h"

std::string Scene::GetName() {
	return scene_name;
}

void Scene::AddButton(sf::Texture texture_button_non_chosen, sf::Texture texture_button_chosen, sf::Vector2f start_pos, std::string new_name) {
	Button* button = new Button(texture_button_non_chosen, texture_button_chosen, start_pos, new_name);
	buttons.push_back(button);
}