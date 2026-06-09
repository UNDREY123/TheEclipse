#pragma once
#include "../Scene.h"

class MainGame : public Scene {
private:
    
public:
    MainGame() : Scene("Затмение") {}
    void GameLoop(sf::RenderWindow& window);
};