#include "BattleScene.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include "../../Camera.h"
#include "../../Rewards.h"
#include "../RewardScene.h"

bool BattleScene::GameLoop(sf::RenderWindow& window) {

    sf::Vector2u windowSize = window.getSize();

    setWindow(&window);

    m_box.setPosition(sf::Vector2f(getWindowSize().x * 6 / 10, getWindowSize().y - m_box.getTexture().getSize().y / 2));

    InitializeMainButtons();

    sf::Sprite background(textures::battle_backgound_mines);
    
    background.setOrigin(sf::Vector2f(background.getTexture().getSize().x /2, background.getTexture().getSize().y / 2));
    background.setPosition(sf::Vector2f(windowSize.x/2, background.getTexture().getSize().y / 2));

    sf::Sprite box2(textures::battle_box2);

    box2.setOrigin(sf::Vector2f(box2.getTexture().getSize().x / 2, box2.getTexture().getSize().y / 2));
    box2.setPosition(sf::Vector2f(box2.getTexture().getSize().x / 2, windowSize.y - box2.getTexture().getSize().y / 2));

    AddDrawableNEW(&background,RenderLayer::BACKGROUND);
    AddDrawableNEW(&box2, RenderLayer::UI);

    CreateSkillsGrid(sf::Vector2f(m_box.getPosition().x - textures::big_button_active.getSize().x/2, m_box.getPosition().y - textures::big_button_active.getSize().y / 1.2));
    CreateItemsGrid(sf::Vector2f(m_box.getPosition().x - textures::big_button_active.getSize().x / 2, m_box.getPosition().y - textures::big_button_active.getSize().y / 1.2));

    Camera* camera = new Camera;

    sf::Vector2f center(windowSize.x / 2.f, windowSize.y / 2.f);
    camera->setPosition(center);
    camera->Update(0.f);
    UpdateEnemyPosition();
    sf::Clock clock;

    while (window.isOpen() && !toClose) {
        UpdateTurnQueue();
        UpdateEnemiesStatus();
        
        float time = clock.getElapsedTime().asMicroseconds();
        clock.restart();
        time /= 300;

        while (const std::optional event = window.pollEvent()) {

            if (m_current_phase == BattlePhase::PLAYER_TURN) {

                if (const sf::Event::MouseButtonPressed* button = event->getIf<sf::Event::MouseButtonPressed>()) {

                    if (button->button == sf::Mouse::Button::Left) {
                        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                        if (m_menu_state == MenuState::ATTACK || m_selected_skill != nullptr || m_selected_item != nullptr) {
                            for (Button* tmp : buttons) {
                                if (tmp->IsCursorCollision(mousePos)) {
                                    tmp->onClick();
                                    EndActiveTurn();
                                }
                            }
                        }

                        if (m_menu_state == MenuState::SKILLS) {
                            for (SkillButton* tmp : m_skill_buttons) {
                                if (tmp->IsCursorCollision(mousePos)) {
                                    tmp->onClick();
                                }
                            }
                        }

                        if (m_menu_state == MenuState::ITEMS) {
                            for (ItemButton* tmp : m_items_buttons) {
                                if (tmp->IsCursorCollision(mousePos)) {
                                    tmp->onClick();
                                }
                            }
                        }

                        for (BattleButton* tmp : m_battle_buttons) {
                            if (tmp->IsCursorCollision(mousePos)) {
                                tmp->onClick();
                            }

                        }
                    }
                    if (button->button == sf::Mouse::Button::Right) {
                        ResetBattleButtons();
                        ResetSkillButtons();
                        ResetItemButtons();
                        m_selected_skill = nullptr;
                        m_selected_item = nullptr;
                        m_menu_state = MenuState::STATUS;
                    }
                }
            }
        }
        UpdateEnemiesStatus();
        window.clear(sf::Color::Black);
        camera->Update(time);
        window.setView(camera->getView());

        ClearLayer(RenderLayer::UI);
        ClearLayer(RenderLayer::DECORATION);
        ClearLayer(RenderLayer::ENEMIES);
        ClearLayer(RenderLayer::CHARACTERS);


        AddDrawableNEW(&m_box, RenderLayer::DECORATION);
        AddDrawableNEW(&box2, RenderLayer::DECORATION);

        if (m_current_phase == BattlePhase::PLAYER_TURN) {

            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

            for (size_t i = 0; i < m_battle_buttons.size(); ++i) {
                if (m_battle_buttons[i] == nullptr || m_battle_buttons[i]->getPressed()) continue;

                if (m_battle_buttons[i]->IsCursorCollision(mousePos)) {
                    m_battle_buttons[i]->SetChosen();
                }
                else m_battle_buttons[i]->SetNonChosen();
            }

            switch (m_menu_state) {

            case MenuState::STATUS: {

                if (m_player != nullptr) {

                    m_player->setMiniSpritePosition(sf::Vector2f(windowSize.x - (m_box.getGlobalBounds().size.x / 2)*1.8, windowSize.y - box2.getGlobalBounds().size.y / 2));
                    AddDrawableNEW(&m_player->getMiniSprite(), RenderLayer::UI);

                    PrintPlayerHPMP();
                }
                break;
            }

            case MenuState::ATTACK: {

                DrawEnemiesSelect(mousePos);

                std::wstring rawStr = L"Атаковать одного врага\nна ( " + std::to_wstring(static_cast<int>((m_player->getRealAttack() * 0.9f))) + L" - " +
                    std::to_wstring(static_cast<int>((m_player->getRealAttack() * 1.1f))) + L" ) очков здоровья";

                sf::String infoStr = rawStr;

                m_main_text.setString(infoStr);
                m_main_text.setOrigin(sf::Vector2f(m_main_text.getScale().x / 2, m_main_text.getScale().y / 2));
                m_main_text.setPosition(sf::Vector2f(windowSize.x - (m_box.getPosition().x / 4) * 4, m_box.getPosition().y * 0.9f));

                AddDrawableNEW(&m_main_text, RenderLayer::UI);
                break;
            }

            case MenuState::SKILLS: {

                for (SkillButton* but : m_skill_buttons) {              

                    but->Update();

                    AddDrawableNEW(&but->GetSprite(), RenderLayer::UI);
                    AddDrawableNEW(&but->GetText(), RenderLayer::UI);

                    if (but == nullptr || but->getPressed()) continue;

                    if (but->IsCursorCollision(mousePos) && but->isAvailable()) {
                        but->SetChosen();
                    }
                    else if (but->isAvailable()) but->SetNonChosen();
                }

                if (m_selected_skill != nullptr) DrawEnemiesSelect(mousePos);

                break;
            }

            case MenuState::ITEMS: {

                for (ItemButton* but : m_items_buttons) {

                    but->Update();

                    AddDrawableNEW(&but->GetSprite(), RenderLayer::UI);
                    AddDrawableNEW(&but->GetText(), RenderLayer::UI);

                    if (but == nullptr || but->getPressed()) continue;

                    if (but->IsCursorCollision(mousePos) && but->isAvailable()) {
                        but->SetChosen();
                    }
                    else if (but->isAvailable()) but->SetNonChosen();
                }

                if (m_selected_item != nullptr) DrawEnemiesSelect(mousePos);
                break;
            }

            case MenuState::RUN: {

                break;
            }
            }
        }

        if(m_menu_state != MenuState::ATTACK && m_selected_skill == nullptr) {
            for (size_t i = 0; i < m_battle_enemy_arr.size(); ++i) {
                if (m_battle_enemy_arr[i] == nullptr || buttons[i] == nullptr) continue;
                AddDrawableNEW(&m_battle_enemy_arr[i]->getMainSprite(), RenderLayer::ENEMIES);
            }
        }       
        
        
        for (BattleButton* button : m_battle_buttons) {
            if (button != nullptr) {
                AddDrawableNEW(&button->GetSprite(), RenderLayer::UI);
                AddDrawableNEW(&button->GetText(), RenderLayer::UI);
            }
        }

        if (isAfterAnimationNeeded) {
            DrawWindowNEW(window);
            SceneTransitionAnimationAfter(window, camera->getView().getCenter(), 1);
            isAfterAnimationNeeded = false;
        }

        for (std::vector<FloatingText*>::iterator it = m_floating_texts.begin(); it != m_floating_texts.end(); ) {
            if ((*it)->Update(time)) {
                AddDrawableNEW(&(*it)->GetText(), RenderLayer::DAMAGE_NUMBER);
                ++it;
            }
            else {
                DeleteDrawableNEW(&(*it)->GetText(), RenderLayer::DAMAGE_NUMBER);
                delete* it;
                it = m_floating_texts.erase(it);
            }
        }

        DrawWindowNEW(window);
        window.display();
    }
    SceneTransitionAnimationBefore(window, camera->getView().getCenter(),1);
    window.clear();
    window.setView(window.getDefaultView());
    RewardScene reward(m_exp_reward,m_player,rewards::potions,m_battle_enemy_arr.size());
    reward.isAfterAnimationNeeded = true;
    reward.RewardSceneLoop(window);
    window.clear();
    window.setView(window.getDefaultView());
    return m_battle_enemy_arr.size() == 0;
}

