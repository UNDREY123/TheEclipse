#include "Scene.h"

std::string Scene::GetName() {
	return scene_name;
}

void Scene::AddButton(sf::Texture texture_button_non_chosen, sf::Texture texture_button_chosen, sf::Vector2f start_pos, std::string new_name) {
	Button* button = new Button(texture_button_non_chosen, texture_button_chosen, start_pos, new_name);
	buttons.push_back(button);

	AddDrawable(&button->GetSprite());
}

void Scene::AddDrawable(sf::Drawable* drawable) {
	drawables.push_back(drawable);
}

void Scene::SceneTransitionAnimationBefore(sf::RenderWindow& window) {
	sf::Vector2u windowSize = window.getSize();

	float radius = windowSize.x;

	sf::CircleShape shape(radius);
	shape.setFillColor(sf::Color::Black);
	shape.setOrigin(sf::Vector2f(radius, radius));
	shape.setPosition(sf::Vector2f(windowSize.x/2, windowSize.y*3));
	shape.setOutlineThickness(20.f);

	sf::Color darkOrange(180, 90, 0);
	shape.setOutlineColor(darkOrange);

	AddDrawable(&shape);
	float speed = .75f;
	sf::Clock clock;
	
	while (shape.getPosition().y > 0) {
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time /= 300;

		window.clear();
		shape.setPosition(sf::Vector2f(shape.getPosition().x, shape.getPosition().y - time*speed));
		DrawWindow(window);
	}	
	DeleteDrawable(drawables.size() - 1);
}

void Scene::SceneTransitionAnimationBefore(sf::RenderWindow& window, sf::Vector2f pos) {
	sf::Vector2u windowSize = window.getSize();

	float radius = windowSize.x;

	sf::CircleShape shape(radius);
	shape.setFillColor(sf::Color::Black);
	shape.setOrigin(sf::Vector2f(radius, radius));
	shape.setPosition(sf::Vector2f(pos.x, pos.y + windowSize.y*2));
	shape.setOutlineThickness(20.f);

	sf::Color darkOrange(180, 90, 0);
	shape.setOutlineColor(darkOrange);

	AddDrawable(&shape);
	float speed = .75f;
	sf::Clock clock;

	while (shape.getPosition().y > 0) {
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time /= 300;

		window.clear();
		shape.setPosition(sf::Vector2f(shape.getPosition().x, shape.getPosition().y - time * speed));
		DrawWindow(window);
	}
	DeleteDrawable(drawables.size() - 1);
}

void Scene::SceneTransitionAnimationAfter(sf::RenderWindow& window) {
	sf::Vector2u windowSize = window.getSize();

	float radius = windowSize.x;

	sf::CircleShape shape(radius);
	shape.setFillColor(sf::Color::Black);
	shape.setOrigin(sf::Vector2f(radius, radius));
	shape.setPosition(sf::Vector2f(windowSize.x / 2, 0));
	shape.setOutlineThickness(20.f);

	sf::Color darkOrange(180, 90, 0);
	shape.setOutlineColor(darkOrange);

	AddDrawable(&shape);
	float speed = .75f;
	sf::Clock clock;
	int y_stopper = -1 * windowSize.y;
	while (shape.getPosition().y > y_stopper*2) {
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time /= 300;

		window.clear();
		shape.setPosition(sf::Vector2f(shape.getPosition().x, shape.getPosition().y - time * speed));
		DrawWindow(window);
	}
	DeleteDrawable(drawables.size() - 1);
}

void Scene::SceneTransitionAnimationAfter(sf::RenderWindow& window, sf::Vector2f pos) {
	sf::Vector2u windowSize = window.getSize();

	float radius = windowSize.x;

	sf::CircleShape shape(radius);
	shape.setFillColor(sf::Color::Black);
	shape.setOrigin(sf::Vector2f(radius, radius));
	shape.setPosition(sf::Vector2f(pos.x, pos.y + windowSize.y/2));
	shape.setOutlineThickness(20.f);

	sf::Color darkOrange(180, 90, 0);
	shape.setOutlineColor(darkOrange);

	AddDrawable(&shape);
	float speed = .75f;
	sf::Clock clock;
	int y_stopper = -1 * windowSize.y;
	while (shape.getPosition().y > y_stopper * 3) {
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time /= 300;

		window.clear();
		shape.setPosition(sf::Vector2f(shape.getPosition().x, shape.getPosition().y - time * speed));
		DrawWindow(window);
	}
	DeleteDrawable(drawables.size() - 1);
}


void Scene::DrawWindow(sf::RenderWindow& window) {
	for (sf::Drawable* tmp : drawables) {
		window.draw(*tmp);
	}
	window.display();
}

void Scene::DeleteDrawable(int i) {
	if (i >= 0 && i < drawables.size()) {
		drawables.erase(drawables.begin() + i);
	}
}