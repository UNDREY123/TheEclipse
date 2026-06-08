#pragma once
#include "../Scene.h"
#include "BattleSceneEnemyCreator.h"
#include "../../Textures.h"
#include "../../Fonts.h"
#include "../../UIElements/SkillButton.h"
#include "../../UIElements/ItemButton.h"
#include "BattleScenePlayer.h"

enum class MenuState {
    STATUS,
    ATTACK,
    SKILLS,
    ITEMS,
    RUN
};
enum class BattlePhase {
    TICKING,
    PLAYER_TURN,
    ENEMY_TURN,
    ANIMATION
};

class BattleScene : public Scene {
private:
    std::vector<BattleSceneEnemy*> m_battle_enemy_arr;
    int m_enemy_count = 0;
    int m_is_correct = true;
    int m_level = 1;

    float m_exp_reward = 0.f;

    BattleSceneEnemyType m_enemy_type;
    std::vector<BattleButton*> m_battle_buttons;
    BattleScenePlayer* m_player = nullptr;

    std::vector<BattleSceneCharacter*> m_turn_queue;

    BattleSceneCharacter* m_active_unit = nullptr;

    BattlePhase m_current_phase = BattlePhase::TICKING;
    MenuState m_menu_state = MenuState::STATUS;

    Skill* m_selected_skill = nullptr;
    Item* m_selected_item = nullptr;

    std::vector<SkillButton*> m_skill_buttons;

    std::vector<ItemButton*> m_items_buttons;
public:
    BattleScene(int enemy_count, int enemy_type, BattleScenePlayer* player) : Scene("Битва!"), m_enemy_count(enemy_count), m_level(1), m_player(player) {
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
        BattleSceneEnemyCreator creator;

        for (int i = 0; i < m_enemy_count; i++) {
            AddBattleEnemy(creator);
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
    }

    void AddBattleEnemy(BattleSceneEnemyCreator& creator) {
        BattleSceneEnemy* enemy = creator.CreateEnemy(m_enemy_type, m_level);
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
                EndActiveTurn();
            }
            else if (m_selected_skill) {
                std::vector<BattleSceneCharacter*> allTargets = { enemy };
                this->m_selected_skill->Apply(this->m_player, allTargets);
                EndActiveTurn();
            }
            else {
                std::vector<BattleSceneCharacter*> allTargets = { enemy };
                this->m_selected_item->Apply(this->m_player, allTargets);
                EndActiveTurn();
            }

            };

        m_battle_enemy_arr.push_back(enemy);
        buttons.push_back(frameButton);

    }

    bool GameLoop(sf::RenderWindow& window);

    void UpdateEnemyPosition(sf::RenderWindow& window) {
        int count = 0;

        ClearLayer(RenderLayer::ENEMIES);
        ClearLayer(RenderLayer::DECORATION);
        ClearLayer(RenderLayer::UI);

        if (m_battle_enemy_arr.empty()) return;

        m_enemy_count = static_cast<int>(m_battle_enemy_arr.size());
        sf::Vector2u windowSize = window.getSize();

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

    void DeleteEnemy(BattleSceneEnemy* enemy, sf::RenderWindow& window) {
        for (size_t i = 0; i < m_enemy_count; ++i) {
            if (m_battle_enemy_arr[i] == enemy) {
                delete m_battle_enemy_arr[i];
                m_battle_enemy_arr.erase(m_battle_enemy_arr.begin() + i);
                m_turn_queue.erase(std::remove(m_turn_queue.begin(), m_turn_queue.end(), enemy), m_turn_queue.end());

                if (i < buttons.size()) {
                    delete buttons[i];
                    buttons.erase(buttons.begin() + i);
                }
                UpdateEnemyPosition(window);
                break;
            }
        }
    }

    void UpdateEnemiesStatus(sf::RenderWindow& window) {
        if (m_battle_enemy_arr.size() == 0) {
            toClose = true;
            return;
        }
        for (int i = m_battle_enemy_arr.size() - 1; i >= 0; --i) {

            BattleSceneEnemy* enemy = m_battle_enemy_arr[i];

            if (enemy != nullptr && enemy->isDead()) {
                DeleteEnemy(enemy, window);
            }
        }
    }

    void InitializeMainButtons() {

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
            m_selected_skill = nullptr;
            m_selected_item = nullptr;
            ResetItemButtons();
            ResetSkillButtons();
            if (m_battle_buttons[0]->getPressed()) this->m_menu_state = MenuState::ATTACK;
            else this->m_menu_state = MenuState::STATUS;
            };

        m_battle_buttons[1]->onClick = [this]() {
            ResetBattleButtons(m_battle_buttons[1]);
            m_selected_skill = nullptr;
            m_selected_item = nullptr;
            ResetItemButtons();
            ResetSkillButtons();
            if (m_battle_buttons[1]->getPressed()) this->m_menu_state = MenuState::SKILLS;
            else this->m_menu_state = MenuState::STATUS;
            };


        m_battle_buttons[2]->onClick = [this]() {
            ResetBattleButtons(m_battle_buttons[2]);
            m_selected_skill = nullptr;
            m_selected_item = nullptr;
            ResetItemButtons();
            ResetSkillButtons();
            if (m_battle_buttons[2]->getPressed()) this->m_menu_state = MenuState::ITEMS;
            else this->m_menu_state = MenuState::STATUS;
            };

        m_battle_buttons[3]->onClick = [this]() {
            ResetBattleButtons();
            ResetSkillButtons();
            m_selected_skill = nullptr;
            m_selected_item = nullptr;
            ResetItemButtons();
            m_player->AddCondition(conditions::defence_buff_instant);
            this->m_menu_state = MenuState::STATUS;
            this->EndActiveTurn();
            };

        m_battle_buttons[4]->onClick = [this]() {
            ResetBattleButtons(m_battle_buttons[4]);
            ResetSkillButtons();
            m_selected_skill = nullptr;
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

    void UpdateTurnQueue(sf::RenderWindow& window) {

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

                    m_active_unit->ApplyOverTimeEffects();
                    m_active_unit->UpdateConditions();

                    if (m_active_unit->isDead() && m_active_unit != m_player) {
                        m_active_unit->setSpeedLeft(1000.f);
                        m_active_unit = nullptr;
                        break;
                    }

                    if (dynamic_cast<BattleSceneEnemy*>(m_active_unit) != nullptr) {
                        m_current_phase = BattlePhase::ENEMY_TURN;
                        ExecuteEnemyAI(dynamic_cast<BattleSceneEnemy*>(m_active_unit), window);

                    }
                    else {
                        m_current_phase = BattlePhase::PLAYER_TURN;
                    }
                    break;
                }
            }
        }
    }

    void EndActiveTurn() {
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
            toClose = true;
        }
    }

    void ExecuteEnemyAI(BattleSceneEnemy* enemy, sf::RenderWindow& window) {
        if (enemy == nullptr || m_player == nullptr) {
            EndActiveTurn();
            return;
        }

        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_real_distribution<double> dist(0.9, 1.1);

        float enemy_attack = enemy->getRealAttack() * dist(gen);

        float random_chance = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        if (random_chance <= enemy->getRealCritChance()) {
            enemy_attack *= enemy->getRealCritDMG();
        }
        m_player->TakeDamage(enemy_attack);

        // camera->Shake(0.5s);

        EndActiveTurn();
    }

    void ResetBattleButtons(BattleButton* button = nullptr) {
        for (BattleButton* but : m_battle_buttons) {
            if (button != nullptr && but == button) but->setIsPressed(!but->getPressed());
            else but->setIsPressed(false);
        }
    }

    void CreateSkillsGrid(sf::RenderWindow& window, sf::Vector2f start) {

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

                    for (BattleButton* btn : m_battle_buttons) btn->setIsPressed(false);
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

    void CreateItemsGrid(sf::RenderWindow& window, sf::Vector2f start) {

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

                    for (BattleButton* btn : m_battle_buttons) btn->setIsPressed(false);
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

    void ResetSkillButtons(SkillButton* pressedSkillButton = nullptr) {
        for (SkillButton* btn : m_skill_buttons) {
            if (btn != nullptr) {
                if (btn == pressedSkillButton) btn->setIsPressed(true);
                else btn->setIsPressed(false);
            }
        }
    }

    void ResetItemButtons(ItemButton* pressedItemButton = nullptr) {
        for (ItemButton* btn : m_items_buttons) {
            if (btn != nullptr) {
                if (btn == pressedItemButton) btn->setIsPressed(true);
                else btn->setIsPressed(false);
            }
        }
    }
};