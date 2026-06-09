#include "Scenes/MainMenu/MainMenu.h"
#include "NameSpaces/Textures.h"
#include <Windows.h>
#include "NameSpaces/Fonts.h"
#include "NameSpaces/Skills.h"
#include "NameSpaces/Conditions.h"

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	textures::setTextures();
	fonts::setFonts();
	conditions::setConditions();
	skills::setSkills();
	MainMenu main_menu;
	main_menu.MainMenuLoop();
	return 0;
}