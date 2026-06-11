#pragma once

#include <string>
#include <vector>
#include <optional>
#include <iostream>
#include "BattleSceneCondition.h"

class BattleSceneCharacter;

// Базовый класс, представляющий навык персонажа в боевой сцене
// Содержит основные характеристики: имя, описание, стоимость маны, эффект

class Skill {
protected:
    sf::String m_name;
    sf::String m_description; // Описание навыка - что он делает
    float m_mana_cost;
    float m_damage_or_heal;
    bool m_is_healing;        // true - лечение, false - урон
    bool m_is_healing_hp;     // true - лечит Здоровье, false - лечит Ману


    TargetType m_target_type;
    Condition* m_effect_to_apply; // Дополнительный статус, который накладывается после применения навыка

public:
    Skill(sf::String name, 
        sf::String desc, 
        float mana, 
        float value, 
        bool is_heal, 
        bool is_hp, 
        TargetType target_type, 
        Condition* cond = nullptr);

    // Устанавливает дополнительный эффект для навыка
    void SetConditionEffect(Condition* cond);

    sf::String getName() const;
    sf::String getDescription() const;
    float getManaCost() const;
    TargetType getTargetType() const;
 
    //Проверяет, может ли caster применить навык
    bool CanCast(BattleSceneCharacter* caster);

    //Применяет навык от caster к целям targets
    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);


};
