#pragma once
#include "../Scene.h"
#include "../../NameSpaces/Textures.h"


class MainMenu : public Scene {
private:
	
public:
	MainMenu() : Scene("Главное меню"){}

	void MainMenuLoop();
}; 