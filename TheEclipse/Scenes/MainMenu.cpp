#include "MainMenu.h"
#include "MainGame.h"
#include <SFML/Graphics.hpp>
#include "../Textures.h"
#include <unordered_map>
#include <string>
#include <iostream>

void MainMenu::MainMenuLoop() {
	sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
	sf::RenderWindow window(desktopMode, "TheEclipse", sf::State::Fullscreen);


	sf::Vector2u windowSize = window.getSize();


	sf::Sprite game_logo(textures::game_logo);
	std::cout << textures::new_game_button.getSize().x <<"\n";
	game_logo.setPosition(sf::Vector2f((windowSize.x - game_logo.getGlobalBounds().size.x)/2, (windowSize.y - game_logo.getGlobalBounds().size.y) / 10));

	AddDrawable(&game_logo);

	
	AddButton(textures::new_game_button, textures::new_game_button_selected, sf::Vector2f((windowSize.x - textures::new_game_button.getSize().x) / 2, (windowSize.y - textures::new_game_button.getSize().y) / 1.58), "NewGame");
	AddButton(textures::exit_button, textures::exit_button_selected, sf::Vector2f((windowSize.x - textures::exit_button.getSize().x) / 2, (windowSize.y - textures::new_game_button.getSize().y) / 1.58 + textures::exit_button.getSize().y*1.5), "Exit");

	buttons[0]->onClick = [&window,this]() {
		MainGame main_game;
		main_game.isAfterAnimationNeeded = true;
		SceneTransitionAnimationBefore(window);
		window.clear();
		main_game.GameLoop(window);
		isAfterAnimationNeeded = true;
	};

	buttons[1]->onClick = [&window, this]() {
		toClose = true;		
	};

	sf::Clock clock;
	while (window.isOpen() && !toClose)	{
		window.clear();
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time /= 300;

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
			if (const sf::Event::KeyPressed* key = event->getIf<sf::Event::KeyPressed>()) {
				if (key->code == sf::Keyboard::Key::Escape) {
					toClose = true;
				}				
			}
			if (const sf::Event::MouseButtonPressed* button = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (button->button == sf::Mouse::Button::Left) {
					sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
					for (Button* tmp : buttons) {
						if (tmp->IsCursorCollision(mousePos)) tmp->onClick();
					}
				}
			}
		}

		sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		for (Button* tmp : buttons) {
			if (tmp->IsCursorCollision(mousePos)) tmp->SetChosen();
			else tmp->SetNonChosen();
		}
		if (isAfterAnimationNeeded) {
			SceneTransitionAnimationAfter(window);
			isAfterAnimationNeeded = false;
		}
		DrawWindow(window);
	}
	SceneTransitionAnimationBefore(window);
	window.close();
}