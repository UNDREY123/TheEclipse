#include <Windows.h>

#include "NameSpaces/Conditions.h"
#include "NameSpaces/Fonts.h"
#include "NameSpaces/Skills.h"
#include "NameSpaces/Textures.h"
#include "Scenes/MainMenu/MainMenu.h"

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    try {
        textures::setTextures();
    }
    catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return -1;
    }
    fonts::setFonts();
    conditions::setConditions();
    skills::setSkills();
    MainMenu main_menu;
    main_menu.MainMenuLoop();
    return 0;
}