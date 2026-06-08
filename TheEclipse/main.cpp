#include "Scenes/MainMenu.h"
#include "Textures.h"
#include <Windows.h>
#include "Fonts.h"
#include "Skills.h"
#include "Conditions.h"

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