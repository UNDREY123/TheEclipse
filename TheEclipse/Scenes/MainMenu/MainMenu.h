#pragma once
#include "../../NameSpaces/Textures.h"
#include "../Scene.h"

class MainMenu : public Scene {
 private:
 public:
  MainMenu() : Scene("Главное меню") {}

  void MainMenuLoop();
};