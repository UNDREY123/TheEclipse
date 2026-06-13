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
        player_mini.loadFromFile("sprites/character/player_mini.png");

        big_window.loadFromFile("sprites/Battle/reward_backgound.png");

        big_button_active.loadFromFile(
            "sprites/UI/BattleScene/big_button_active.png");
        big_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/big_button_non_active.png");
        big_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/big_button_pressed.png");

        abilites_button_active.loadFromFile(
            "sprites/UI/BattleScene/abilites_button_active.png");
        abilites_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/abilites_button_non_active.png");
        abilites_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/abilites_button_pressed.png");

        attack_button_active.loadFromFile(
            "sprites/UI/BattleScene/attack_button_active.png");
        attack_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/attack_button_non_active.png");
        attack_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/attack_button_pressed.png");

        blank_button_active.loadFromFile(
            "sprites/UI/BattleScene/blank_button_active.png");
        blank_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/blank_button_non_active.png");
        blank_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/blank_button_pressed.png");

        defend_button_active.loadFromFile(
            "sprites/UI/BattleScene/defend_button_active.png");
        defend_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/defend_button_non_active.png");
        defend_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/defend_button_pressed.png");

        items_button_active.loadFromFile(
            "sprites/UI/BattleScene/items_button_active.png");
        items_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/items_button_non_active.png");
        items_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/items_button_pressed.png");

        run_button_active.loadFromFile(
            "sprites/UI/BattleScene/run_button_active.png");
        run_button_non_active.loadFromFile(
            "sprites/UI/BattleScene/run_button_non_active.png");
        run_button_pressed.loadFromFile(
            "sprites/UI/BattleScene/run_button_pressed.png");

        // player_texture_down.loadFromFile("mc_down.jpg");
        // player_texture_up.loadFromFile("mc_up.jpg");
        // player_texture_left.loadFromFile("mc_left.jpg");
        // player_texture_right.loadFromFile("mc_right.jpg");

        dangeon_border_up.loadFromFile(
            "sprites/Decorations/Floor/dangeon_border_up.png");
        dangeon_border_right.loadFromFile(
            "sprites/Decorations/Floor/dangeon_border_right.png");
        dangeon_border_down.loadFromFile(
            "sprites/Decorations/Floor/dangeon_border_down.png");
        dangeon_border_left.loadFromFile(
            "sprites/Decorations/Floor/dangeon_border_left.png");

        dark_floor_tile.loadFromFile("sprites/Decorations/Floor/dark_floor.png");
        floor_tile.loadFromFile("sprites/Decorations/Floor/floor_tile.png");
        wall_400x400.loadFromFile("sprites/Decorations/Walls/wall400x400.jpg");
        main_floor.loadFromFile("sprites/Decorations/Floor/main_floor.png");
        dangeon_floor.loadFromFile("sprites/Decorations/Floor/dangeon_floor.png");
        wall_hor.loadFromFile("sprites/Decorations/Walls/border_hor.png");
        wall_ver.loadFromFile("sprites/Decorations/Walls/border_ver.png");
        enter.loadFromFile("sprites/Decorations/Walls/enter.png");

        main_menu_button.loadFromFile("sprites/UI/MainMenu/main_menu_button.png");
        main_menu_button_selected.loadFromFile(
            "sprites/UI/MainMenu/main_menu_button_active.png");

        game_logo.loadFromFile("sprites/UI/MainMenu/game_logo2.png");

        enemy_non_chosen_background.loadFromFile(
            "sprites/UI/BattleScene/enemy_non_chosen_background.png");
        enemy_chosen_background.loadFromFile(
            "sprites/UI/BattleScene/enemy_chosen_background.png");

        battle_slime_big.loadFromFile("sprites/Enemies/Slime/slime_fight_big.png");

        exit_button.loadFromFile("sprites/UI/MainMenu/exit_button.png");
        exit_button_selected.loadFromFile(
            "sprites/UI/MainMenu/exit_button_active.png");

        new_game_button.loadFromFile("sprites/UI/MainMenu/newgame.png");
        new_game_button_selected.loadFromFile(
            "sprites/UI/MainMenu/newgame_active2.png");

        battle_backgound_mines.loadFromFile("sprites/Battle/battle_backgound.png");

        battle_box.loadFromFile("sprites/Battle/battle_elem1_2.png");
        battle_box2.loadFromFile("sprites/Battle/battle_elem2.png");

        for (int i = 0; i < 5; i++) {
            player_textures_down[i].loadFromFile("sprites/character_2/front/front_" +
                std::to_string(i + 1) + ".png");
            player_textures_up[i].loadFromFile("sprites/character_2/back/back_" +
                std::to_string(i + 1) + ".png");
            player_textures_left[i].loadFromFile("sprites/character_2/left/left_" +
                std::to_string(i + 1) + ".png");
            player_textures_right[i].loadFromFile("sprites/character_2/right/right_" +
                std::to_string(i + 1) + ".png");
        }

        for (int i = 0; i < 4; i++) {
            slime_textures_down[i].loadFromFile("sprites/Enemies/Slime/down/frame_" +
                std::to_string(i + 1) + ".png");
            slime_textures_up[i].loadFromFile("sprites/Enemies/Slime/up/frame_" +
                std::to_string(i + 1) + ".png");
            slime_textures_left[i].loadFromFile("sprites/Enemies/Slime/left/frame_" +
                std::to_string(i + 1) + ".png");
            slime_textures_right[i].loadFromFile("sprites/Enemies/Slime/right/frame_" +
                std::to_string(i + 1) + ".png");
        }
    }
}  // namespace textures
