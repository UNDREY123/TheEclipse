#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

namespace fonts {

inline sf::Font pixel_font;

static void setFonts() {
  pixel_font.openFromFile("Fonts/PressStart2P-Regular.ttf");
}
}  // namespace fonts
