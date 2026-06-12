#include "RewardScene.h"

#include <SFML/Graphics.hpp>

#include "../../NameSpaces/Fonts.h"
#include "../../UIElements/Camera.h"

// Основной цикл сцены награды
// Отображает результаты боя: победа/поражение, полученный опыт, изменение
// характеристик, полученные предметы
void RewardScene::RewardSceneLoop(sf::RenderWindow& window) {
  sf::Vector2u windowSize = window.getSize();

  // Создание фонового окна для информации
  sf::Sprite box(textures::big_window);
  box.setOrigin(sf::Vector2f(box.getTexture().getSize().x / 2,
                             box.getTexture().getSize().y / 2));
  box.setPosition(
      sf::Vector2f(windowSize.x / 2, box.getTexture().getSize().y * 0.68));
  AddDrawableNEW(&box, RenderLayer::BACKGROUND);

  // Создание главного текста (победа/поражение)
  sf::Text main_text(fonts::pixel_font);
  main_text.setFillColor(sf::Color::White);
  main_text.setCharacterSize(120);

  if (m_player->isDead() || m_enemies_count != 0)
    main_text.setString(L"Вы проиграли");
  else
    main_text.setString(L"Вы победили");
  main_text.setOrigin(sf::Vector2f(main_text.getLocalBounds().size.x / 2,
                                   main_text.getLocalBounds().size.y / 2));
  main_text.setPosition(sf::Vector2f(windowSize.x / 2, windowSize.y * 0.1f));
  AddDrawableNEW(&main_text, RenderLayer::UI);

  AddButton(textures::main_menu_button, textures::main_menu_button_selected,
            sf::Vector2f(windowSize.x / 2, windowSize.y * 0.8f), "Next",
            L"Далее", fonts::pixel_font, sf::Color::Yellow, sf::Color::White,
            40);

  // При нажатии кнопки "Далее" происходит закрытие сцены
  buttons[0]->onClick = [&window, this]() { toClose = true; };

  sf::Text stat_text(fonts::pixel_font);
  stat_text.setFillColor(sf::Color::White);
  stat_text.setCharacterSize(24);

  Camera camera;

  sf::Vector2f center(windowSize.x / 2.f, windowSize.y / 2.f);
  camera.setPosition(center);
  camera.Update(0.f);

  // Сохранение старых значений характеристик для сравнения
  float old_lvl = m_player->getLVL();
  float old_speed = m_player->getBaseSpeed();
  float old_HP = m_player->getBaseHP();
  float old_mana = m_player->getBaseMana();
  float old_attack = m_player->getBaseAttack();
  float old_agility = m_player->getBaseAgility();
  float old_defence = m_player->getBaseDefence();

  float old_crit_chance = m_player->getBaseCritChance();
  float old_crit_DMG = m_player->getBaseCritDMG();

  // Начисляние опыта и повышение уровня только при победе
  if (!m_player->isDead() && m_enemies_count == 0) {
    m_player->GiveExp(m_exp_reward);
    m_player->LevelUP();
  } else {
    m_exp_reward = 0;
  }

  // Формирование строки со статистикой (старые значения --> новые значения)
  stat_text.setString(
      L"Опыта получено:         " +
      std::to_wstring(static_cast<int>(m_exp_reward)) +
      L"\n\nДо следующего уровня:   " +
      std::to_wstring(static_cast<int>(m_player->getEXPToNextLVL())) +
      L"\n\nУровень:                " +
      std::to_wstring(static_cast<int>(old_lvl)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getLVL())) +
      L"\n\nЗдоровье:               " +
      std::to_wstring(static_cast<int>(old_HP)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseHP())) +
      L"\n\nМана:                   " +
      std::to_wstring(static_cast<int>(old_mana)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseMana())) +
      L"\n\nАтака:                  " +
      std::to_wstring(static_cast<int>(old_attack)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseAttack())) +
      L"\n\nЗащита:                 " +
      std::to_wstring(static_cast<int>(old_defence)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseDefence())) +
      L"\n\nЛовкость:               " +
      std::to_wstring(static_cast<int>(old_agility)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseAgility())) +
      L"\n\nСкорость :              " +
      std::to_wstring(static_cast<int>(old_speed)) + L"  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseSpeed())) +
      L"\n\nШанс крит. попадания  : " +
      std::to_wstring(static_cast<int>(old_crit_chance * 100)) + L"%  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseCritChance() * 100)) +
      L"%\n\nУрон крит. попадания  : " +
      std::to_wstring(static_cast<int>(old_crit_DMG * 100)) + L"%  -->  " +
      std::to_wstring(static_cast<int>(m_player->getBaseCritDMG() * 100)) +
      L"%");

  stat_text.setOrigin(sf::Vector2f(stat_text.getLocalBounds().size.x / 2,
                                   stat_text.getLocalBounds().size.y / 2));
  stat_text.setPosition(sf::Vector2f(windowSize.x / 2, windowSize.y * 0.45f));

  AddDrawableNEW(&stat_text, RenderLayer::UI);

  // Генератор случайных чисел для выпадения предметов
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> distrib(
      0, 2);  // 0 - не выпал, 1 или 2 - количество

  std::wstring rawStr = L"Получены предметы : ";
  std::wstring rawStr2 = L"Никакие предметы не получены";

  sf::Text rew_text(fonts::pixel_font);
  rew_text.setFillColor(sf::Color::White);
  rew_text.setCharacterSize(24);
  sf::String infoStr = "";

  bool gotten_any = false;

  if (!m_player->isDead() && m_enemies_count == 0) {
    for (Item* item : m_reward) {
      int rew = distrib(gen);
      if (rew != 0) {
        m_player->AddItem(item, rew);  // Добавление предмета игроку
        rawStr += L" " + item->getName() + L" X " + std::to_wstring(rew);
        gotten_any = true;
      }
    }
  }

  // Отображение списка полученных предметов или сообщение об их отсутствии
  if (gotten_any)
    infoStr = rawStr;
  else
    infoStr = rawStr2;

  rew_text.setString(infoStr);
  rew_text.setOrigin(sf::Vector2f(rew_text.getLocalBounds().size.x / 2,
                                  rew_text.getLocalBounds().size.y / 2));
  rew_text.setPosition(sf::Vector2f(windowSize.x / 2, windowSize.y * 0.7f));

  AddDrawableNEW(&rew_text, RenderLayer::UI);

  sf::Clock clock;

  // Основной игровой цикл
  while (window.isOpen() && !toClose) {
    window.clear();

    // Обработка событий
    while (const std::optional event = window.pollEvent()) {
      // Закрытие окна
      if (event->is<sf::Event::Closed>()) window.close();

      // Нажатие ESC - выход
      if (const sf::Event::KeyPressed* key =
              event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
          toClose = true;
        }
      }
      // Обработка кликов по кнопкам
      if (const sf::Event::MouseButtonPressed* button =
              event->getIf<sf::Event::MouseButtonPressed>()) {
        if (button->button == sf::Mouse::Button::Left) {
          sf::Vector2f mousePos =
              window.mapPixelToCoords(sf::Mouse::getPosition(window));
          for (Button* tmp : buttons) {
            if (tmp->IsCursorCollision(mousePos)) tmp->onClick();
          }
        }
      }
    }

    sf::Vector2f mousePos =
        window.mapPixelToCoords(sf::Mouse::getPosition(window));

    // Обновление состояния кнопок (подсветка при наведении)
    for (Button* tmp : buttons) {
      if (tmp->IsCursorCollision(mousePos))
        tmp->SetChosen();
      else
        tmp->SetNonChosen();
    }

    // Анимация перехода после появления сцены (если нужна)
    if (isAfterAnimationNeeded) {
      SceneTransitionAnimationAfter(window);
      isAfterAnimationNeeded = false;
    }

    DrawWindowNEW(window);
    window.display();
  }

  // Анимация выхода из сцены
  SceneTransitionAnimationBefore(window, camera.getView().getCenter(), 1);
  window.clear();
  window.setView(window.getDefaultView());
}