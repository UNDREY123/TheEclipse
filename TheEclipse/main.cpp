#include "Scenes/MainMenu.h"
#include "Textures.h"

int main()
{
    textures::setTextures();
    MainMenu main_menu;
    main_menu.MainMenuLoop();
    return 0;
}