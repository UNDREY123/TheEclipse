#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <array>

namespace textures {
  //inline sf::Texture player_texture_down;
  //inline sf::Texture player_texture_up;
  //inline sf::Texture player_texture_left;
  //inline sf::Texture player_texture_right;
  inline sf::Texture wall_400x400;
  inline sf::Texture game_logo;
  inline sf::Texture exit_button_selected;
  inline sf::Texture exit_button;
  inline sf::Texture new_game_button_selected;
  inline sf::Texture new_game_button;
  inline std::array<sf::Texture, 5> player_textures_down;
  inline std::array<sf::Texture, 5> player_textures_up;
  inline std::array<sf::Texture, 5> player_textures_left;
  inline std::array<sf::Texture, 5> player_textures_right;


  static void setTextures() {
    //player_texture_down.loadFromFile("mc_down.jpg");
    //player_texture_up.loadFromFile("mc_up.jpg");
    //player_texture_left.loadFromFile("mc_left.jpg");
    //player_texture_right.loadFromFile("mc_right.jpg");

    wall_400x400.loadFromFile("sprites/Decorations/Walls/wall400x400.jpg");

    game_logo.loadFromFile("sprites/UI/MainMenu/game_logo2.png");

    exit_button.loadFromFile("sprites/UI/MainMenu/exit_button.png");
    exit_button_selected.loadFromFile("sprites/UI/MainMenu/exit_button_active.png");

    new_game_button.loadFromFile("sprites/UI/MainMenu/newgame.png");
    new_game_button_selected.loadFromFile("sprites/UI/MainMenu/newgame_active2.png");
    for (int i = 0; i < 5; i++) {
      player_textures_down[i].loadFromFile("sprites/character/bottom/" +
                                           std::to_string(i + 1) + ".png");
      player_textures_up[i].loadFromFile("sprites/character/top/" +
                                         std::to_string(i + 1) + ".png");
      player_textures_left[i].loadFromFile("sprites/character/left/" +
                                           std::to_string(i + 1) + ".png");
      player_textures_right[i].loadFromFile("sprites/character/right/" +
                                            std::to_string(i + 1) + ".png");
    }
  }
}
