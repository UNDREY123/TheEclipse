#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <array>

namespace fonts {

    inline sf::Font pixel_font;

    static void setFonts() {       

        pixel_font.openFromFile("Fonts/PressStart2P-Regular.ttf");

    }
}
