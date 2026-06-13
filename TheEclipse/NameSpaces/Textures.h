#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

namespace textures {
// inline sf::Texture player_texture_down;
// inline sf::Texture player_texture_up;
// inline sf::Texture player_texture_left;
// inline sf::Texture player_texture_right;
inline sf::Texture floor_tile;
inline sf::Texture dark_floor_tile;
inline sf::Texture main_floor;
inline sf::Texture dangeon_floor;

inline sf::Texture wall_hor;
inline sf::Texture wall_ver;
inline sf::Texture dangeon_border_up;
inline sf::Texture dangeon_border_right;
inline sf::Texture dangeon_border_down;
inline sf::Texture dangeon_border_left;
inline sf::Texture enter;
inline sf::Texture wall_400x400;
inline sf::Texture game_logo;
inline sf::Texture exit_button_selected;
inline sf::Texture exit_button;
inline sf::Texture new_game_button_selected;
inline sf::Texture new_game_button;

inline sf::Texture enemy_non_chosen_background;
inline sf::Texture enemy_chosen_background;

inline sf::Texture battle_slime_big;

inline sf::Texture main_menu_button_selected;
inline sf::Texture main_menu_button;

inline sf::Texture battle_backgound_mines;
inline sf::Texture battle_box;
inline sf::Texture battle_box2;

inline sf::Texture abilites_button_active;
inline sf::Texture abilites_button_non_active;
inline sf::Texture abilites_button_pressed;

inline sf::Texture attack_button_active;
inline sf::Texture attack_button_non_active;
inline sf::Texture attack_button_pressed;

inline sf::Texture blank_button_active;
inline sf::Texture blank_button_non_active;
inline sf::Texture blank_button_pressed;

inline sf::Texture defend_button_active;
inline sf::Texture defend_button_non_active;
inline sf::Texture defend_button_pressed;

inline sf::Texture items_button_active;
inline sf::Texture items_button_non_active;
inline sf::Texture items_button_pressed;

inline sf::Texture run_button_active;
inline sf::Texture run_button_non_active;
inline sf::Texture run_button_pressed;

inline sf::Texture big_button_active;
inline sf::Texture big_button_non_active;
inline sf::Texture big_button_pressed;

inline sf::Texture big_window;

inline std::array<sf::Texture, 5> player_textures_down;
inline std::array<sf::Texture, 5> player_textures_up;
inline std::array<sf::Texture, 5> player_textures_left;
inline std::array<sf::Texture, 5> player_textures_right;

inline std::array<sf::Texture, 4> slime_textures_down;
inline std::array<sf::Texture, 4> slime_textures_up;
inline std::array<sf::Texture, 4> slime_textures_left;
inline std::array<sf::Texture, 4> slime_textures_right;

inline sf::Texture player_mini;

static void load_texture(sf::Texture& texture, const std::string& path) {
  if (!texture.loadFromFile(path)) {
    throw std::runtime_error("Error: file " + path + " not find.");
  }
}

static void setTextures() {
  load_texture(player_mini, "sprites/character/player_mini.png");

  load_texture(big_window, "sprites/Battle/reward_backgound.png");

  load_texture(big_button_active,
               "sprites/UI/BattleScene/big_button_active.png");
  load_texture(big_button_non_active,
               "sprites/UI/BattleScene/big_button_non_active.png");
  load_texture(big_button_pressed,
               "sprites/UI/BattleScene/big_button_pressed.png");

  load_texture(abilites_button_active,
               "sprites/UI/BattleScene/abilites_button_active.png");
  load_texture(abilites_button_non_active,
               "sprites/UI/BattleScene/abilites_button_non_active.png");
  load_texture(abilites_button_pressed,
               "sprites/UI/BattleScene/abilites_button_pressed.png");

  load_texture(attack_button_active,
               "sprites/UI/BattleScene/attack_button_active.png");
  load_texture(attack_button_non_active,
               "sprites/UI/BattleScene/attack_button_non_active.png");
  load_texture(attack_button_pressed,
               "sprites/UI/BattleScene/attack_button_pressed.png");

  load_texture(blank_button_active,
               "sprites/UI/BattleScene/blank_button_active.png");
  load_texture(blank_button_non_active,
               "sprites/UI/BattleScene/blank_button_non_active.png");
  load_texture(blank_button_pressed,
               "sprites/UI/BattleScene/blank_button_pressed.png");

  load_texture(defend_button_active,
               "sprites/UI/BattleScene/defend_button_active.png");
  load_texture(defend_button_non_active,
               "sprites/UI/BattleScene/defend_button_non_active.png");
  load_texture(defend_button_pressed,
               "sprites/UI/BattleScene/defend_button_pressed.png");

  load_texture(items_button_active,
               "sprites/UI/BattleScene/items_button_active.png");
  load_texture(items_button_non_active,
               "sprites/UI/BattleScene/items_button_non_active.png");
  load_texture(items_button_pressed,
               "sprites/UI/BattleScene/items_button_pressed.png");

  load_texture(run_button_active,
               "sprites/UI/BattleScene/run_button_active.png");
  load_texture(run_button_non_active,
               "sprites/UI/BattleScene/run_button_non_active.png");
  load_texture(run_button_pressed,
               "sprites/UI/BattleScene/run_button_pressed.png");

  load_texture(dangeon_border_up,
               "sprites/Decorations/Floor/dangeon_border_up.png");
  load_texture(dangeon_border_right,
               "sprites/Decorations/Floor/dangeon_border_right.png");
  load_texture(dangeon_border_down,
               "sprites/Decorations/Floor/dangeon_border_down.png");
  load_texture(dangeon_border_left,
               "sprites/Decorations/Floor/dangeon_border_left.png");

  load_texture(dark_floor_tile, "sprites/Decorations/Floor/dark_floor.png");
  load_texture(floor_tile, "sprites/Decorations/Floor/floor_tile.png");
  load_texture(wall_400x400, "sprites/Decorations/Walls/wall400x400.jpg");
  load_texture(main_floor, "sprites/Decorations/Floor/main_floor.png");
  load_texture(dangeon_floor, "sprites/Decorations/Floor/dangeon_floor.png");
  load_texture(wall_hor, "sprites/Decorations/Walls/border_hor.png");
  load_texture(wall_ver, "sprites/Decorations/Walls/border_ver.png");
  load_texture(enter, "sprites/Decorations/Walls/enter.png");

  load_texture(main_menu_button, "sprites/UI/MainMenu/main_menu_button.png");
  load_texture(main_menu_button_selected,
               "sprites/UI/MainMenu/main_menu_button_active.png");

  load_texture(game_logo, "sprites/UI/MainMenu/game_logo2.png");

  load_texture(enemy_non_chosen_background,
               "sprites/UI/BattleScene/enemy_non_chosen_background.png");
  load_texture(enemy_chosen_background,
               "sprites/UI/BattleScene/enemy_chosen_background.png");

  load_texture(battle_slime_big, "sprites/Enemies/Slime/slime_fight_big.png");

  load_texture(exit_button, "sprites/UI/MainMenu/exit_button.png");
  load_texture(exit_button_selected,
               "sprites/UI/MainMenu/exit_button_active.png");

  load_texture(new_game_button, "sprites/UI/MainMenu/newgame.png");
  load_texture(new_game_button_selected,
               "sprites/UI/MainMenu/newgame_active2.png");

  load_texture(battle_backgound_mines, "sprites/Battle/battle_backgound.png");

  load_texture(battle_box, "sprites/Battle/battle_elem1_2.png");
  load_texture(battle_box2, "sprites/Battle/battle_elem2.png");

  for (int i = 0; i < 5; i++) {
    load_texture(player_textures_down[i], "sprites/character_2/front/front_" +
                                              std::to_string(i + 1) + ".png");
    load_texture(player_textures_up[i], "sprites/character_2/back/back_" +
                                            std::to_string(i + 1) + ".png");
    load_texture(player_textures_left[i], "sprites/character_2/left/left_" +
                                              std::to_string(i + 1) + ".png");
    load_texture(player_textures_right[i], "sprites/character_2/right/right_" +
                                               std::to_string(i + 1) + ".png");
  }

  for (int i = 0; i < 4; i++) {
    load_texture(slime_textures_down[i], "sprites/Enemies/Slime/down/frame_" +
                                             std::to_string(i + 1) + ".png");
    load_texture(slime_textures_up[i], "sprites/Enemies/Slime/up/frame_" +
                                           std::to_string(i + 1) + ".png");
    load_texture(slime_textures_left[i], "sprites/Enemies/Slime/left/frame_" +
                                             std::to_string(i + 1) + ".png");
    load_texture(slime_textures_right[i], "sprites/Enemies/Slime/right/frame_" +
                                              std::to_string(i + 1) + ".png");
  }
}
}  // namespace textures
