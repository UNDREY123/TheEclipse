#pragma once
#include "../Scene.h"
#include "BattleSceneEnemyCreator.h"
#include "BattleScenePlayer.h"
#include "../../NameSpaces/Fonts.h"
#include "../../UIElements/SkillButton.h"
#include "../../UIElements/ItemButton.h"
#include "../../UIElements/FloatingText.h"

// Состояние меню боя
enum class MenuState {
    STATUS,
    ATTACK,
    SKILLS,
    ITEMS,
    RUN
};
enum class BattlePhase {
    TICKING, // Подсчёт времени до следующего хода
    PLAYER_TURN,
    ENEMY_TURN,
    ANIMATION
};

// Класс боевой сцены
// Управляет всем процессом боя: очередью ходов, действиями игрока и врагов, анимациями
class BattleScene : public Scene {
private:
    std::vector<BattleSceneEnemy*> m_battle_enemy_arr;
    int m_enemy_count = 0;
    int m_level = 1;

    float m_exp_reward = 0.f; // Опыт за победу

    BattleSceneEnemyType m_enemy_type;

    std::vector<BattleButton*> m_battle_buttons;

    BattleScenePlayer* m_player = nullptr;

    std::vector<BattleSceneCharacter*> m_turn_queue; // Очередь ходов

    BattleSceneCharacter* m_active_unit = nullptr;

    BattlePhase m_current_phase = BattlePhase::TICKING;
    MenuState m_menu_state = MenuState::STATUS;

    // Выбранные действия
    Skill* m_selected_skill = nullptr;
    Item* m_selected_item = nullptr;

    std::vector<SkillButton*> m_skill_buttons;

    std::vector<ItemButton*> m_items_buttons;

    std::vector<FloatingText*> m_floating_texts;

    sf::Text m_main_text;
    sf::Sprite m_box;
public:
    BattleScene(int enemy_count, int enemy_type, BattleScenePlayer* player);

    // Создаёт вылетающий текст в точке pos
    void SpawnFloatingText(sf::String value, sf::Vector2f pos, sf::Color color);

    void AddBattleEnemy();

    // Основной игровой цикл боя
    bool GameLoop(sf::RenderWindow& window);

    // Обновляет позиции всех врагов на сцене
    void UpdateEnemyPosition();

    void DeleteEnemy(BattleSceneEnemy* enemy);

    void UpdateEnemiesStatus();

    void InitializeMainButtons();

    // Обновляет очередь ходов (пересчёт скоростей)
    void UpdateTurnQueue();

    void EndActiveTurn();

    void ResetBattleButtons(BattleButton* button = nullptr);

    // Создаёт сетку кнопок навыков
    void CreateSkillsGrid(sf::Vector2f start);

    // Создаёт сетку кнопок предметов
    void CreateItemsGrid(sf::Vector2f start);

    // Выполняет ход врага
    void ExecuteEnemyAI(BattleSceneEnemy* enemy);

    void ResetSkillButtons(SkillButton* pressedSkillButton = nullptr);

    void ResetItemButtons(ItemButton* pressedItemButton = nullptr);

    // Отрисовывает выделение врагов при выборе цели
    void DrawEnemiesSelect(sf::Vector2f mousePos);

    // Проигрывает анимацию встряски при попадании по цели
    void PlayHitShakeAnimation(BattleSceneCharacter* target);

    // Проигрывает анимацию атаки врага
    void PlayEnemyAttackAnimation(BattleSceneCharacter* attacker);

    void PrintPlayerHPMP();
};