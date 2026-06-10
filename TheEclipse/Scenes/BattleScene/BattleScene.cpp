#include "BattleScene.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include "../../UIElements/Camera.h"
#include "../RewardScene/RewardScene.h"
#include "../../NameSpaces/Rewards.h"

bool BattleScene::GameLoop(sf::RenderWindow& window) {

    if (m_player->getRealHP() <= 0.f) return 0;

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
        camera->Update(getElapsedTime());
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

                    std::wstring rawStr = but->getItem()->getName() + L" ( " + std::to_wstring(static_cast<int>(but->getItem()->getCount())) + L" Осталось )\n\n" + but->getItem()->getDescription();
                    sf::String infoStr = rawStr;

                    but->Update();
                    but->setText(infoStr);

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
            if ((*it)->Update()) {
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

BattleScene::BattleScene(int enemy_count, int enemy_type, BattleScenePlayer* player) : Scene("Битва!"), m_enemy_count(enemy_count), m_level(1), m_player(player),
m_main_text(fonts::pixel_font), m_box(textures::battle_box) {
    switch (enemy_type) {
    case 1:
        m_enemy_type = BattleSceneEnemyType::SLIME;
        break;
    case 2:
        m_enemy_type = BattleSceneEnemyType::SKELETON;
        break;
    case 3:
        m_enemy_type = BattleSceneEnemyType::ZOMBIE;
        break;
    }

    for (int i = 0; i < m_enemy_count; i++) {
        AddBattleEnemy();
    }

    if (m_player != nullptr) {
        m_turn_queue.push_back(m_player);
    }

    for (BattleSceneEnemy* enemy : m_battle_enemy_arr) {
        m_exp_reward += enemy->getExp();
        if (enemy != nullptr) {
            m_turn_queue.push_back(enemy);
        }
    }
    for (BattleSceneCharacter* unit : m_turn_queue) {
        if (unit != nullptr) {
            unit->setSpeedLeft(1000.f);
        }
    }

    m_main_text.setFillColor(sf::Color::White);
    m_main_text.setCharacterSize(24);

    m_box.setOrigin(sf::Vector2f(m_box.getTexture().getSize().x / 2, m_box.getTexture().getSize().y / 2));
    AddDrawableNEW(&m_box, RenderLayer::UI);
}

void BattleScene::SpawnFloatingText(sf::String value, sf::Vector2f pos, sf::Color color) {
    m_floating_texts.push_back(new FloatingText(value, pos, color, fonts::pixel_font));
}

void BattleScene::AddBattleEnemy() {
    BattleSceneEnemy* enemy = BattleSceneEnemyCreator::CreateEnemy(m_enemy_type, m_level);
    if (enemy == nullptr) return;

    Button* frameButton = new Button(
        textures::enemy_non_chosen_background,
        textures::enemy_chosen_background,
        sf::Vector2f(0.f, 0.f), "button", "",
        fonts::pixel_font, sf::Color::White, sf::Color::White, 24
    );

    sf::FloatRect enemyBounds = enemy->getMainSprite().getGlobalBounds();
    sf::Vector2u frameTextureSize = textures::enemy_non_chosen_background.getSize();

    float scaleX = enemyBounds.size.x / static_cast<float>(frameTextureSize.x);
    float scaleY = enemyBounds.size.y / static_cast<float>(frameTextureSize.y);

    frameButton->GetSprite().setScale(sf::Vector2f(scaleX * 1.1f, scaleY * 1.1f));

    frameButton->onClick = [enemy, this]() {
        if (enemy == nullptr) return;

        if (m_selected_skill == nullptr && m_selected_item == nullptr) {
            std::random_device rd;
            std::mt19937 gen(rd());

            std::uniform_real_distribution<double> dist(0.9, 1.1);

            float player_attack = m_player->getRealAttack() * dist(gen);

            float random_chance = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
            if (random_chance <= m_player->getRealCritChance()) {
                player_attack *= m_player->getRealCritDMG();
            }
            enemy->TakeDamage(player_attack);            
        }

        else if (m_selected_skill) {
            this->m_selected_skill->Apply(this->m_player, { enemy });
        }
        else {
            this->m_selected_item->Apply(this->m_player, { enemy });
        }
        float damage_taken = enemy->getHpDecrease();

        if (damage_taken > 0.f) this->SpawnFloatingText(std::to_wstring(static_cast<int>(damage_taken)), enemy->getMainSprite().getPosition(), sf::Color::Red);

        PlayHitShakeAnimation(enemy);
        EndActiveTurn();

        };

    m_battle_enemy_arr.push_back(enemy);
    buttons.push_back(frameButton);

}

void BattleScene::UpdateEnemyPosition() {
    int count = 0;

    ClearLayer(RenderLayer::ENEMIES);
    ClearLayer(RenderLayer::DECORATION);
    ClearLayer(RenderLayer::UI);

    if (m_battle_enemy_arr.empty()) return;

    m_enemy_count = static_cast<int>(m_battle_enemy_arr.size());
    sf::Vector2u windowSize = (*m_window).getSize();

    for (BattleSceneEnemy* enemy : m_battle_enemy_arr) {
        if (enemy == nullptr || buttons[count] == nullptr) {
            count++;
            continue;
        }

        sf::Vector2f enemyPos(
            static_cast<float>(windowSize.x) / (m_enemy_count + 1) * (count + 1),
            static_cast<float>(windowSize.y) / 3.5f
        );

        enemy->setMainSpritePosition(enemyPos);
        buttons[count]->SetPosition(enemyPos);

        sf::FloatRect enemyBounds = enemy->getMainSprite().getGlobalBounds();
        sf::Vector2u frameTextureSize = textures::enemy_non_chosen_background.getSize();

        float scaleX = enemyBounds.size.x / static_cast<float>(frameTextureSize.x);
        float scaleY = enemyBounds.size.y / static_cast<float>(frameTextureSize.y);


        AddDrawableNEW(&enemy->getMainSprite(), RenderLayer::ENEMIES);
        AddDrawableNEW(&buttons[count]->GetSprite(), RenderLayer::DECORATION);
        AddDrawableNEW(&buttons[count]->GetText(), RenderLayer::UI);

        count++;
    }
}

void BattleScene::DeleteEnemy(BattleSceneEnemy* enemy) {
    for (size_t i = 0; i < m_enemy_count; ++i) {
        if (m_battle_enemy_arr[i] == enemy) {
            delete m_battle_enemy_arr[i];
            m_battle_enemy_arr.erase(m_battle_enemy_arr.begin() + i);
            m_turn_queue.erase(std::remove(m_turn_queue.begin(), m_turn_queue.end(), enemy), m_turn_queue.end());

            if (i < buttons.size()) {
                delete buttons[i];
                buttons.erase(buttons.begin() + i);
            }
            UpdateEnemyPosition();
            break;
        }
    }
}

void BattleScene::UpdateEnemiesStatus() {
    if (m_battle_enemy_arr.size() == 0) {
        toClose = true;
        return;
    }
    for (int i = m_battle_enemy_arr.size() - 1; i >= 0; --i) {

        BattleSceneEnemy* enemy = m_battle_enemy_arr[i];

        if (enemy != nullptr && enemy->isDead()) {
            DeleteEnemy(enemy);
        }
    }
}

void BattleScene::InitializeMainButtons() {

    if (!m_window) return;

    BattleButton* attack_button = new BattleButton(textures::attack_button_non_active, textures::attack_button_active, textures::attack_button_pressed,
        sf::Vector2f(0.f, 0.f), "Атака", L"Атака", fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), 24, sf::Vector2f(0, 0));

    m_battle_buttons.push_back(attack_button);

    BattleButton* abilities_button = new BattleButton(textures::abilites_button_non_active, textures::abilites_button_active, textures::abilites_button_pressed,
        sf::Vector2f(0.f, 0.f), "Навыки", L"Навыки", fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), 24, sf::Vector2f(0, 0));

    m_battle_buttons.push_back(abilities_button);

    BattleButton* items_button = new BattleButton(textures::items_button_non_active, textures::items_button_active, textures::items_button_pressed,
        sf::Vector2f(0.f, 0.f), "Предметы", L"Предметы", fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), 24, sf::Vector2f(10, 0));

    m_battle_buttons.push_back(items_button);

    BattleButton* defend_button = new BattleButton(textures::defend_button_non_active, textures::defend_button_active, textures::defend_button_pressed,
        sf::Vector2f(0.f, 0.f), "Защита", L"Защита", fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), 24, sf::Vector2f(0, 0));

    m_battle_buttons.push_back(defend_button);

    BattleButton* run_button = new BattleButton(textures::run_button_non_active, textures::run_button_active, textures::run_button_pressed,
        sf::Vector2f(0.f, 0.f), "Побег", L"Побег", fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), 24, sf::Vector2f(0, 0));

    m_battle_buttons.push_back(run_button);

    m_battle_buttons[0]->onClick = [this]() {

        ResetBattleButtons(m_battle_buttons[0]);       
        ResetItemButtons();
        ResetSkillButtons();

        m_selected_skill = nullptr;
        m_selected_item = nullptr;

        if (m_battle_buttons[0]->getPressed()) this->m_menu_state = MenuState::ATTACK;
        else this->m_menu_state = MenuState::STATUS;
        };

    m_battle_buttons[1]->onClick = [this]() {

        ResetBattleButtons(m_battle_buttons[1]);        
        ResetItemButtons();
        ResetSkillButtons();

        m_selected_skill = nullptr;
        m_selected_item = nullptr;

        if (m_battle_buttons[1]->getPressed()) this->m_menu_state = MenuState::SKILLS;
        else this->m_menu_state = MenuState::STATUS;
        };


    m_battle_buttons[2]->onClick = [this]() {

        ResetBattleButtons(m_battle_buttons[2]);
        ResetItemButtons();
        ResetSkillButtons();

        m_selected_skill = nullptr;
        m_selected_item = nullptr;

        if (m_battle_buttons[2]->getPressed()) this->m_menu_state = MenuState::ITEMS;
        else this->m_menu_state = MenuState::STATUS;
        };

    m_battle_buttons[3]->onClick = [this]() {

        ResetBattleButtons();
        ResetSkillButtons();
        ResetItemButtons();

        m_selected_skill = nullptr;
        m_selected_item = nullptr;        

        m_player->AddCondition(conditions::defence_buff_instant);

        this->m_menu_state = MenuState::STATUS;
        this->EndActiveTurn();
        };

    m_battle_buttons[4]->onClick = [this]() {

        ResetBattleButtons(m_battle_buttons[4]);
        ResetSkillButtons();
        ResetItemButtons();

        m_selected_skill = nullptr;
        m_selected_item = nullptr;

        this->m_menu_state = MenuState::RUN;
        toClose = true;
        };

    float PosX = run_button->GetSprite().getGlobalBounds().size.x / 2 + 40.f;
    float PosY = (*m_window).getSize().y - run_button->GetSprite().getGlobalBounds().size.y / 2 - 20.f;

    for (int i = m_battle_buttons.size() - 1; i >= 0; i--) {
        m_battle_buttons[i]->SetPosition(sf::Vector2f(PosX, PosY));
        PosY -= run_button->GetSprite().getGlobalBounds().size.y;
    }

    for (BattleButton* button : m_battle_buttons) {
        AddDrawableNEW(&button->GetSprite(), RenderLayer::EFFECTS);
        AddDrawableNEW(&button->GetText(), RenderLayer::UI);
    }
}

void BattleScene::UpdateTurnQueue() {

    if (m_current_phase != BattlePhase::TICKING) return;

    m_turn_queue.erase(
        std::remove_if(m_turn_queue.begin(), m_turn_queue.end(),
            [](BattleSceneCharacter* c) { return c == nullptr || c->isDead(); }),
        m_turn_queue.end()
    );

    while (m_current_phase == BattlePhase::TICKING) {
        for (BattleSceneCharacter* unit : m_turn_queue) {

            float new_speed_left = unit->getSpeedLeft() - unit->getRealSpeed();
            unit->setSpeedLeft(new_speed_left);

            if (new_speed_left <= 0.f) {
                m_active_unit = unit;

                bool isPlayer = (dynamic_cast<BattleSceneEnemy*>(m_active_unit) == nullptr);

                m_active_unit->ApplyOverTimeEffects();
                m_active_unit->UpdateConditions();

                float HOT = m_active_unit->getHpIncrease();
                float DOT = m_active_unit->getHpDecrease();

                if (isPlayer && HOT != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(HOT)), m_active_unit->getMiniSpritePosition(),sf::Color::Green);
                else if(HOT != 0.f)SpawnFloatingText(std::to_wstring(static_cast<int>(HOT)), m_active_unit->getMainSpritePosition(), sf::Color::Green);

                if (isPlayer && DOT != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(DOT)), m_active_unit->getMiniSpritePosition(), sf::Color::Magenta);
                else if (DOT != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(DOT)), m_active_unit->getMainSpritePosition(), sf::Color::Magenta);

                if (m_active_unit->isDead() && m_active_unit != m_player) {
                    m_active_unit->setSpeedLeft(1000.f);
                    ClearLayer(RenderLayer::DAMAGE_NUMBER);
                    m_active_unit = nullptr;
                    break;
                }

                if (!isPlayer && m_active_unit != nullptr) {
                    m_current_phase = BattlePhase::ENEMY_TURN;
                    ExecuteEnemyAI(dynamic_cast<BattleSceneEnemy*>(m_active_unit));

                }
                else {
                    m_current_phase = BattlePhase::PLAYER_TURN;
                }
                break;
            }
        }
    }
}

void BattleScene::EndActiveTurn() {
    if (m_active_unit != nullptr) {
        m_active_unit->setSpeedLeft(1000.f);
    }

    m_active_unit = nullptr;
    m_current_phase = BattlePhase::TICKING;
    m_menu_state = MenuState::STATUS;
    ResetBattleButtons();
    ResetItemButtons();
    ResetSkillButtons();
    m_selected_skill = nullptr;
    m_selected_item = nullptr;

    if (m_player != nullptr && m_player->getRealHP() <= 0.f) {
        std::cout << "Игрок погиб! (Game Over).\n";
        ClearLayer(RenderLayer::DAMAGE_NUMBER);
        toClose = true;
    }
}

void BattleScene::ExecuteEnemyAI(BattleSceneEnemy* enemy) {
    if (enemy == nullptr || m_player == nullptr) {
        EndActiveTurn();
        return;
    }
    std::cout<<"Защита игрока: " << m_player->getRealDefence()<<"\n";

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<double> dist(0.9, 1.1);

    float enemy_attack = enemy->getRealAttack() * dist(gen);

    float random_chance = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

    if (random_chance <= enemy->getRealCritChance()) {
        enemy_attack *= enemy->getRealCritDMG();
    }

    m_player->TakeDamage(enemy_attack);    

    PlayEnemyAttackAnimation(enemy);

    float damage_taken = m_player->getHpDecrease();
    if (damage_taken > 0) this->SpawnFloatingText(std::to_wstring(static_cast<int>(damage_taken)), m_player->getMiniSprite().getPosition(), sf::Color::Red);

    PlayHitShakeAnimation(m_player);

    EndActiveTurn();
}

void BattleScene::ResetBattleButtons(BattleButton* button) {
    for (BattleButton* but : m_battle_buttons) {
        if (button != nullptr && but == button) but->setIsPressed(!but->getPressed());
        else but->setIsPressed(false);
    }
}

void BattleScene::CreateSkillsGrid(sf::Vector2f start) {

    for (SkillButton* btn : m_skill_buttons) {
        delete btn;
    }
    m_skill_buttons.clear();

    std::vector<Skill*> playerSkills = m_player->getChosenSkills();

    int col = 0;
    int row = 0;

    for (Skill* skill : playerSkills) {
        if (!skill) continue;

        std::wstring rawStr = skill->getName() + L" ( " + std::to_wstring(static_cast<int>(skill->getManaCost())) + L" Маны )\n\n" + skill->getDescription();

        sf::String btnText = rawStr;

        SkillButton* abBtn = new SkillButton(
            textures::big_button_non_active, textures::big_button_active, textures::big_button_pressed, textures::big_button_non_active,
            sf::Vector2f(start.x + textures::big_button_active.getSize().x * col, start.y + textures::big_button_active.getSize().y * row), "ability_btn", btnText,
            fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), sf::Color(36, 20, 7), 18, m_player, skill, sf::Vector2f(0.f, 0.f));


        abBtn->onClick = [this, skill, abBtn]() {

            this->m_selected_skill = skill;

            if (skill->getTargetType() == TargetType::ALL || skill->getTargetType() == TargetType::SELF) {

                std::vector<BattleSceneCharacter*> allTargets(this->m_battle_enemy_arr.begin(), this->m_battle_enemy_arr.end());

                this->m_selected_skill->Apply(this->m_player, allTargets);

                if (skill->getTargetType() == TargetType::SELF) {

                        float heal = m_player->getHpIncrease();
                        float damage = m_player->getHpDecrease();

                        if (heal != 0.f)SpawnFloatingText(std::to_wstring(static_cast<int>(heal)), m_player->getMiniSpritePosition(), sf::Color::Green);

                        if (damage != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(damage)), m_player->getMiniSpritePosition(), sf::Color::Red);
                }

                for (BattleButton* btn : m_battle_buttons) btn->setIsPressed(false);

                if (skill->getTargetType() == TargetType::ALL) {
                    for (BattleSceneEnemy* enemy : m_battle_enemy_arr) {

                        PlayHitShakeAnimation(enemy);

                        float heal = enemy->getHpIncrease();
                        float damage = enemy->getHpDecrease();

                        if (heal != 0.f)SpawnFloatingText(std::to_wstring(static_cast<int>(heal)), enemy->getMainSpritePosition(), sf::Color::Green);

                        if (damage != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(damage)), enemy->getMainSpritePosition(), sf::Color::Red);
                    }
                }

                this->EndActiveTurn();

            }
            else {
                this->ResetSkillButtons(abBtn);
            }
            };

        m_skill_buttons.push_back(abBtn);
        col++;
        if (col > 1) {
            col = 0;
            row++;
        }
    }
}

void BattleScene::CreateItemsGrid(sf::Vector2f start) {

    for (ItemButton* btn : m_items_buttons) {
        delete btn;
    }
    m_items_buttons.clear();

    std::vector<Item*> playerItems = m_player->getChosenItems();

    int col = 0;
    int row = 0;

    for (Item* item : playerItems) {
        if (!item) continue;

        std::wstring rawStr = item->getName() + L" ( " + std::to_wstring(static_cast<int>(item->getCount())) + L" Осталось )\n\n" + item->getDescription();

        sf::String btnText = rawStr;

        ItemButton* abBtn = new ItemButton(
            textures::big_button_non_active, textures::big_button_active, textures::big_button_pressed, textures::big_button_non_active,
            sf::Vector2f(start.x + textures::big_button_active.getSize().x * col, start.y + textures::big_button_active.getSize().y * row), "ability_btn", btnText,
            fonts::pixel_font, sf::Color::Yellow, sf::Color::White, sf::Color(36, 20, 7), sf::Color(36, 20, 7), 18, m_player, item, sf::Vector2f(0.f, 0.f));


        abBtn->onClick = [this, item, abBtn]() {

            this->m_selected_item = item;

            if (item->getTargetType() == TargetType::ALL || item->getTargetType() == TargetType::SELF) {

                std::vector<BattleSceneCharacter*> allTargets(this->m_battle_enemy_arr.begin(), this->m_battle_enemy_arr.end());

                this->m_selected_item->Apply(this->m_player, allTargets);

                if(item->getTargetType() == TargetType::SELF) {
                    float heal = m_player->getHpIncrease();
                    float damage = m_player->getHpDecrease();

                    if (heal != 0.f)SpawnFloatingText(std::to_wstring(static_cast<int>(heal)), m_player->getMiniSpritePosition(), sf::Color::Green);

                    if (damage != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(damage)), m_player->getMiniSpritePosition(), sf::Color::Red);
                }

                for (BattleButton* btn : m_battle_buttons) btn->setIsPressed(false);

                if (item->getTargetType() == TargetType::ALL) {
                    for (BattleSceneEnemy* enemy : m_battle_enemy_arr) {

                        PlayHitShakeAnimation(enemy);

                        float heal = enemy->getHpIncrease();
                        float damage = enemy->getHpDecrease();

                        if (heal != 0.f)SpawnFloatingText(std::to_wstring(static_cast<int>(heal)), enemy->getMainSpritePosition(), sf::Color::Green);

                        if (damage != 0.f) SpawnFloatingText(std::to_wstring(static_cast<int>(damage)), enemy->getMainSpritePosition(), sf::Color::Red);
                    }
                }

                this->EndActiveTurn();

            }
            else {
                this->ResetItemButtons(abBtn);
            }
            };

        m_items_buttons.push_back(abBtn);
        col++;
        if (col > 1) {
            col = 0;
            row++;
        }
    }
}

void BattleScene::ResetSkillButtons(SkillButton* pressedSkillButton) {
    for (SkillButton* btn : m_skill_buttons) {
        if (btn != nullptr) {
            if (btn == pressedSkillButton) btn->setIsPressed(true);
            else btn->setIsPressed(false);
        }
    }
}

void BattleScene::ResetItemButtons(ItemButton* pressedItemButton) {
    for (ItemButton* btn : m_items_buttons) {
        if (btn != nullptr) {
            if (btn == pressedItemButton) btn->setIsPressed(true);
            else btn->setIsPressed(false);
        }
    }
}

void BattleScene::DrawEnemiesSelect(sf::Vector2f mousePos) {

    for (size_t i = 0; i < m_battle_enemy_arr.size(); ++i) {

        if (m_battle_enemy_arr[i] == nullptr || buttons[i] == nullptr) continue;

        BattleSceneEnemy* enemy = m_battle_enemy_arr[i];
        Button* tmp = buttons[i];

        AddDrawableNEW(&enemy->getMainSprite(), RenderLayer::ENEMIES);
        AddDrawableNEW(&tmp->GetSprite(), RenderLayer::CHARACTERS);

        if (tmp->IsCursorCollision(mousePos)) {
            tmp->SetChosen();

            sf::String sfName(enemy->getName(), std::locale(""));

            std::wstring wName = sfName.toWideString();

            std::wstring rawStr = wName + L" [Ур. " + std::to_wstring(enemy->getLVL()) + L"]\n" +
                L"Здоровье: " + std::to_wstring(static_cast<int>(enemy->getRealHP())) +
                L" / " + std::to_wstring(static_cast<int>(enemy->getRealMaxHP()));

            sf::String infoStr = rawStr;

            sf::Vector2f enemyPos = enemy->getMainSprite().getPosition();
            float enemyHeight = enemy->getMainSprite().getGlobalBounds().size.y;

            tmp->UpdateInfoText(infoStr, enemyPos, enemyHeight);

            AddDrawableNEW(&tmp->GetText(), RenderLayer::UI);
        }
        else {
            tmp->SetNonChosen();
            tmp->GetText().setString("");
        }
    }

}

void BattleScene::PlayHitShakeAnimation(BattleSceneCharacter* target) {
    if (target == nullptr) return;

    bool isPlayer = (dynamic_cast<BattleSceneEnemy*>(target) == nullptr);

    sf::Sprite& activeSprite = isPlayer ? target->getMiniSprite() : target->getMainSprite();
    RenderLayer targetLayer = isPlayer ? RenderLayer::UI : RenderLayer::ENEMIES;

    ClearLayer(RenderLayer::UI);

    if (!isPlayer) AddDrawableNEW(&m_player->getMiniSprite(), RenderLayer::UI);

    sf::Vector2f originalPos = activeSprite.getPosition();

    DeleteDrawableNEW(&activeSprite, targetLayer);

    float totalDuration = 0.4f;
    float shakeSpeed = 0.03f;
    float shakeIntensity = 15.f;

    sf::Clock animationClock;

    for (Button* button : buttons) {
        if (button != nullptr) {
            DeleteDrawableNEW(&button->GetSprite(), RenderLayer::CHARACTERS);
            DeleteDrawableNEW(&button->GetText(), RenderLayer::UI);
        }
    }

    for (BattleButton* button : m_battle_buttons) {
        if (button != nullptr) {
            AddDrawableNEW(&button->GetText(), RenderLayer::UI);
        }
    }

    while (animationClock.getElapsedTime().asSeconds() < totalDuration) {

        (*m_window).clear(sf::Color::Black);

        PrintPlayerHPMP();

        float elapsed = animationClock.getElapsedTime().asSeconds();

        float offsetX = std::sin(elapsed * (1.f / shakeSpeed)) * shakeIntensity;

        activeSprite.setPosition(sf::Vector2f(originalPos.x + offsetX, originalPos.y));

        DrawWindowNEW((*m_window));

        (*m_window).draw(activeSprite);

        for (std::vector<FloatingText*>::iterator it = m_floating_texts.begin(); it != m_floating_texts.end(); ) {
            if ((*it)->Update()) {
                (*m_window).draw((*it)->GetText());
                ++it;
            }
            else {
                DeleteDrawableNEW(&(*it)->GetText(), RenderLayer::DAMAGE_NUMBER);
                delete* it;
                it = m_floating_texts.erase(it);
            }
        }

        (*m_window).display();
    }

    activeSprite.setPosition(originalPos);
    AddDrawableNEW(&activeSprite, targetLayer);
}

void BattleScene::PlayEnemyAttackAnimation(BattleSceneCharacter* attacker) {
    if (attacker == nullptr) return;

    sf::Sprite& activeSprite = attacker->getMainSprite();

    sf::Vector2f originalPos = activeSprite.getPosition();

    float totalDuration = 0.5f;
    float attackDistance = 45.f;
    sf::Clock animationClock;

    ClearLayer(RenderLayer::UI);
    DeleteDrawableNEW(&activeSprite, RenderLayer::ENEMIES);

    AddDrawableNEW(&m_player->getMiniSprite(), RenderLayer::UI);

    for (BattleButton* button : m_battle_buttons) {
        if (button != nullptr) {
            AddDrawableNEW(&button->GetText(), RenderLayer::UI);
        }
    }

    while (animationClock.getElapsedTime().asSeconds() < totalDuration) {

        (*m_window).clear(sf::Color::Black);
        PrintPlayerHPMP();
        float progress = animationClock.getElapsedTime().asSeconds() / totalDuration;
        float elapsed = animationClock.getElapsedTime().asSeconds();
        float offsetY = std::sin(progress * 3.14159f) * attackDistance;

        activeSprite.setPosition(sf::Vector2f(originalPos.x, originalPos.y + offsetY));

        DrawWindowNEW((*m_window));
        (*m_window).draw(activeSprite);

        for (std::vector<FloatingText*>::iterator it = m_floating_texts.begin(); it != m_floating_texts.end(); ) {
            if ((*it)->Update()) {
                (*m_window).draw((*it)->GetText());
                ++it;
            }
            else {
                DeleteDrawableNEW(&(*it)->GetText(), RenderLayer::DAMAGE_NUMBER);
                delete* it;
                it = m_floating_texts.erase(it);
            }
        }

        (*m_window).display();
    }

    activeSprite.setPosition(originalPos);
    AddDrawableNEW(&activeSprite, RenderLayer::ENEMIES);
}

void BattleScene::PrintPlayerHPMP() {
    DeleteDrawableNEW(&m_main_text, RenderLayer::UI);
    sf::String sfName(m_player->getName(), std::locale(""));

    std::wstring wName = sfName.toWideString();

    std::wstring rawHP;
    std::wstring rawMana;

    std::wstring rawStr = wName + L" [Ур." + std::to_wstring(m_player->getLVL()) + L"]\n\n";
    if(static_cast<int>(m_player->getRealHP()) == 0) 
        rawHP = L"Здоровье: 1 / " + std::to_wstring(static_cast<int>(m_player->getRealMaxHP())) + L"\n\n";
    else
        rawHP = L"Здоровье: " + std::to_wstring(static_cast<int>(m_player->getRealHP())) + L" / " + std::to_wstring(static_cast<int>(m_player->getRealMaxHP())) + L"\n\n";

    if (static_cast<int>(m_player->getRealMana()) == 0)
        rawMana = L"Мана: 1 / " + std::to_wstring(static_cast<int>(m_player->getRealMaxMana())) + L"\n\n";
    else
        rawMana = L"Мана: " + std::to_wstring(static_cast<int>(m_player->getRealMana())) + L" / " + std::to_wstring(static_cast<int>(m_player->getRealMaxMana()));

    sf::String infoStr = rawStr + rawHP + rawMana;

    m_main_text.setString(infoStr);
    m_main_text.setOrigin(sf::Vector2f(m_main_text.getScale().x / 2, m_main_text.getScale().y / 2));
    m_main_text.setPosition(sf::Vector2f(getWindowSize().x - (m_box.getGlobalBounds().size.x / 2) * 1.55f, getWindowSize().y - (m_box.getGlobalBounds().size.y / 2) * 1.2));

    AddDrawableNEW(&m_main_text, RenderLayer::UI);
}
