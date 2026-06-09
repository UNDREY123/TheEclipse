#pragma once
#include "../Scene.h"
#include "BattleSceneEnemyCreator.h"
#include "BattleScenePlayer.h"
#include "../../NameSpaces/Fonts.h"
#include "../../UIElements/SkillButton.h"
#include "../../UIElements/ItemButton.h"
#include "../../UIElements/FloatingText.h"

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

    std::vector<FloatingText*> m_floating_texts;

    sf::Text m_main_text;
    sf::Sprite m_box;
public:
    BattleScene(int enemy_count, int enemy_type, BattleScenePlayer* player);

    void SpawnFloatingText(sf::String value, sf::Vector2f pos, sf::Color color);

    void AddBattleEnemy();

    bool GameLoop(sf::RenderWindow& window);

    void UpdateEnemyPosition();

    void DeleteEnemy(BattleSceneEnemy* enemy);

    void UpdateEnemiesStatus();

    void InitializeMainButtons();

    void UpdateTurnQueue();

    void EndActiveTurn();

    void ResetBattleButtons(BattleButton* button = nullptr);

    void CreateSkillsGrid(sf::Vector2f start);

    void CreateItemsGrid(sf::Vector2f start);

    void ExecuteEnemyAI(BattleSceneEnemy* enemy);

    void ResetSkillButtons(SkillButton* pressedSkillButton = nullptr);

    void ResetItemButtons(ItemButton* pressedItemButton = nullptr);

    void DrawEnemiesSelect(sf::Vector2f mousePos);

    void PlayHitShakeAnimation(BattleSceneCharacter* target);

    void PlayEnemyAttackAnimation(BattleSceneCharacter* attacker);

    void PrintPlayerHPMP();
};