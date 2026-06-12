#include "MainMenu.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <unordered_map>

#include "../../NameSpaces/Textures.h"
#include "../../NameSpaces/fonts.h"
#include "../MainGame/MainGame.h"

// Главный цикл главного меню игры
void MainMenu::MainMenuLoop() {
  // Получаем разрешение текущего экрана пользователя для запуска в Fullscreen
  sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
  sf::RenderWindow window(desktopMode, "TheEclipse", sf::State::Fullscreen);

  sf::Vector2u windowSize = window.getSize();

  // Настройка и позиционирование логотипа игры
  sf::Sprite game_logo(textures::game_logo);
  std::cout << textures::new_game_button.getSize().x << "\n";

  // Центрируем логотип по горизонтали и смещаем в верхнюю часть экрана (1/10 от
  // высоты)
  game_logo.setPosition(
      sf::Vector2f((windowSize.x - game_logo.getGlobalBounds().size.x) / 2,
                   (windowSize.y - game_logo.getGlobalBounds().size.y) / 10));

  // Регистрируем логотип в кастомном менеджере отрисовки на слое интерфейса
  AddDrawableNEW(&game_logo, RenderLayer::UI);

  // Создание кнопки "Новая игра" (передаем текстуры обычного/выбранного
  // состояний, шрифт, цвета и текст)
  AddButton(textures::main_menu_button, textures::main_menu_button_selected,
            sf::Vector2f(windowSize.x / 2, windowSize.y / 1.7f), "NewGame",
            L"Новая игра", fonts::pixel_font, sf::Color::Yellow,
            sf::Color::White, 40);

  // Создание кнопки "Выход" со смещением вниз относительно первой кнопки
  AddButton(textures::main_menu_button, textures::main_menu_button_selected,
            sf::Vector2f(windowSize.x / 2,
                         windowSize.y / 1.7f +
                             textures::main_menu_button.getSize().y * 1.35f),
            "Exit", L"Выход", fonts::pixel_font, sf::Color::Yellow,
            sf::Color::White, 40);

  // Назначаем поведение (коллбэк) для первой кнопки через лямбда-выражение
  buttons[0]->onClick = [&window, this]() {
    MainGame main_game;  // Создаем экземпляр игры
    main_game.isAfterAnimationNeeded =
        true;  // Запрашиваем анимацию появления после загрузки
    SceneTransitionAnimationBefore(
        window);  // Проигрываем анимацию затухания меню
    window.clear();
    main_game.GameLoop(
        window);  // Передаем управление окном в цикл игры (блокирующий вызов)
    isAfterAnimationNeeded =
        true;  // Запрашиваем анимацию появления меню после возврата из игры
  };

  // Назначаем поведение для второй кнопки (Выход)
  buttons[1]->onClick = [&window, this]() {
    toClose = true;  // Выставляем флаг для выхода из цикла меню
  };

  sf::Clock clock;
  // Основной цикл работы главного меню
  while (window.isOpen() && !toClose) {
    window.clear();

    // Расчет дельты времени (деление на 300 подгоняет масштаб под логику
    // анимаций меню)
    float time = clock.getElapsedTime().asMicroseconds();
    clock.restart();
    time /= 300;

    // Опрос системных событий окна (SFML 3.x)
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) window.close();

      if (const sf::Event::KeyPressed* key =
              event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
          toClose = true;  // Закрываем меню по кнопке Escape
        }
      }

      // Проверка кликов мыши
      if (const sf::Event::MouseButtonPressed* button =
              event->getIf<sf::Event::MouseButtonPressed>()) {
        if (button->button == sf::Mouse::Button::Left) {
          // Переводим пиксельные координаты курсора в координаты игрового
          // мира/вида
          sf::Vector2f mousePos =
              window.mapPixelToCoords(sf::Mouse::getPosition(window));

          // Проверяем, на какую кнопку нажали, и вызываем её onClick метод
          for (Button* tmp : buttons) {
            if (tmp->IsCursorCollision(mousePos)) tmp->onClick();
          }
        }
      }
    }

    // Логика подсвечивания кнопок при наведении курсора (Hover Effect)
    sf::Vector2f mousePos =
        window.mapPixelToCoords(sf::Mouse::getPosition(window));
    for (Button* tmp : buttons) {
      if (tmp->IsCursorCollision(mousePos)) {
        tmp->SetChosen();  // Меняем текстуру/цвет кнопки на активную
      } else {
        tmp->SetNonChosen();  // Возвращаем дефолтную текстуру
      }
    }

    // Если игра только запустилась или мы вернулись из геймплея — играем
    // анимацию появления
    if (isAfterAnimationNeeded) {
      SceneTransitionAnimationAfter(window);
      isAfterAnimationNeeded = false;
    }

    // Отрисовываем все элементы меню на экране
    DrawWindowNEW(window);
    window.display();
  }

  // Анимация затухания перед полным закрытием приложения
  SceneTransitionAnimationBefore(window);
  window.close();
}