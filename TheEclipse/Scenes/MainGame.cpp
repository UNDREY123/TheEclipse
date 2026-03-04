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

    sf::Vector2u windowSize = window.getSize();

    sf::CircleShape shape(400.f);
    shape.setFillColor(sf::Color::White);
    AddDrawable(&shape);

    sf::RectangleShape shape1(sf::Vector2f(400.f, 400.f));
    shape1.setFillColor(sf::Color::White);
    AddDrawable(&shape1);

    sf::RectangleShape shape2(sf::Vector2f(400.f, 200.f));
    shape2.setFillColor(sf::Color::White);
    AddDrawable(&shape2);


    CollisionController* collisionController = new CollisionController();

    Player* player = new Player(textures::player_textures_down[0], 5,
        sf::Vector2f(0, 0), 10, collisionController);

    AddDrawable(&player->getSprite());

    Wall* wall1 = new Wall(textures::wall_400x400, sf::Vector2f(500.f, 500.f));
    Wall* wall2 = new Wall(textures::wall_400x400, sf::Vector2f(-500.f, 500.f));
    AddDrawable(&wall1->getSprite());
    AddDrawable(&wall2->getSprite());

    collisionController->addObject("wall", "wall1", wall1->getSprite().getGlobalBounds());
    collisionController->addObject("wall", "wall2", wall2->getSprite().getGlobalBounds());

    Camera* camera = new Camera(player);

    sf::Clock clock;
    
    bool isAnimationShown = false;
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

        if (player->getPosition().x <= 400 && player->getPosition().x >= 0 && player->getPosition().y <= 200 && player->getPosition().y >= 0) {
            shape2.setFillColor(sf::Color(255, 255, 255, 100));
        }
        else {
            shape2.setFillColor(sf::Color(255, 255, 255, 255));
        }

        if (player->getState() == State::WALK && player->getDirection() == Direction::RIGHT) {

        }
        if (!isAnimationShown) {
            int step = player->getPosition().x - windowSize.x / 2;
            SceneTransitionAnimationAfter(window, player->getPosition().x - windowSize.x/2);
            isAnimationShown = true;
        }
        //window.draw(player->getHitbox());
        DrawWindow(window);
       
    }
    window.clear();
    window.setView(window.getDefaultView());

}