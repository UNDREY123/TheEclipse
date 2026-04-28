#include "Scenes/MainMenu.h"
#include "Textures.h"

int main() {
  setlocale(LC_ALL, "");
  textures::setTextures();
  MainMenu main_menu;
  main_menu.MainMenuLoop();
  return 0;
}