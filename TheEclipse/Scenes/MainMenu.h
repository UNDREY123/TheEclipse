#pragma once
#include "Scene.h"


class MainMenu : public Scene {
private:
public:
	MainMenu() : Scene("Главное меню") {}

	void MainMenuLoop();
}; 