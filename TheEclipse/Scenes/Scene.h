#pragma once
#include <string>
#include <iostream>
#include <optional>

#include "../UIElements/Button.h"

class Scene {

 private:
  std::string scene_name;
  std::vector<sf::Drawable*> drawables;

 public:
  bool toClose = false;
  bool isAfterAnimationNeeded = false;

  std::vector<Button*> buttons;

  Scene(std::string name) : scene_name(name) {}

  std::string GetName();

  void AddDrawable(sf::Drawable* drawable);
  void DeleteDrawable(int i);
  void AddButton(sf::Texture texture_button_non_chosen,
                 sf::Texture texture_button_chosen, sf::Vector2f start_pos,
                 std::string new_name);

  void SceneTransitionAnimationBefore(sf::RenderWindow& window);
  void SceneTransitionAnimationBefore(sf::RenderWindow& window,
                                      sf::Vector2f pos);
  void SceneTransitionAnimationAfter(sf::RenderWindow& window);
  void SceneTransitionAnimationAfter(sf::RenderWindow& window,
                                     sf::Vector2f pos);
  void DrawWindow(sf::RenderWindow& window);
};