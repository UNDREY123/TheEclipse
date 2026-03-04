#include "MainGame.h"
#include "Scene.h"
#include <SFML/Graphics.hpp>
#include "../Player.h"
#include "../Wall.h"
#include "../Camera.h"
#include "../Textures.h"
#include "../CollisionController.h"
#include <unordered_map>
#include <string>
#include <iostream>

void MainGame::GameLoop(sf::RenderWindow& window) {

    sf::CircleShape shape(400.f);
    shape.setFillColor(sf::Color::White);

    sf::RectangleShape shape1(sf::Vector2f(400.f, 400.f));
    shape1.setFillColor(sf::Color::White);

    sf::RectangleShape shape2(sf::Vector2f(400.f, 200.f));
    shape2.setFillColor(sf::Color::White);


    CollisionController* collisionController = new CollisionController();

    Player* player = new Player(textures::player_textures_down[0], 5,
        sf::Vector2f(0, 0), 10, collisionController);

    Wall* wall1 = new Wall(textures::wall_400x400, sf::Vector2f(500.f, 500.f));
    Wall* wall2 = new Wall(textures::wall_400x400, sf::Vector2f(-500.f, 500.f));

    collisionController->addObject("wall", "wall1", wall1->getSprite().getGlobalBounds());
    collisionController->addObject("wall", "wall2", wall2->getSprite().getGlobalBounds());

    Camera* camera = new Camera(player);

    sf::Clock clock;
    while (window.isOpen() && !toClose)
    {
        float time = clock.getElapsedTime().asMicroseconds();
        clock.restart();
        time /= 300;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                toClose = true;
            }
            if (const sf::Event::KeyPressed* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    toClose = true;
                }
            }
        }

        player->Update(time);
        window.clear(sf::Color::Black);
        camera->Update(time);
        window.setView(camera->getView());
        window.draw(shape);
        window.draw(shape1);
        window.draw(player->getSprite());

        if (player->getPosition().x <= 400 && player->getPosition().x >= 0 && player->getPosition().y <= 200 && player->getPosition().y >= 0) {
            shape2.setFillColor(sf::Color(255, 255, 255, 100));
        }
        else {
            shape2.setFillColor(sf::Color(255, 255, 255, 255));
        }

        if (player->getState() == State::WALK && player->getDirection() == Direction::RIGHT) {

        }
        window.draw(shape2);
        window.draw(wall1->getSprite());
        window.draw(wall2->getSprite());
        //window.draw(player->getHitbox());
        window.display();
    }
    window.clear();
    window.setView(window.getDefaultView());

}