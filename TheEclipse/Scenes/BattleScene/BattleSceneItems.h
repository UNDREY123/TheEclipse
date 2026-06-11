#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>
#include "BattleSceneCondition.h"

class BattleSceneCharacter;

//Класс расходуемого предмета
//Предметы могут лечить, наносить урон или накладывать эффекты
//Аналог класса Skill, но с дополнительной механикой количества

class Item {
private:
    sf::String m_name;
    sf::String m_description;

    static const int MAX_STACK_SIZE = 99;

    int m_count;

    float m_damage_or_heal;
    bool m_is_healing; // true - лечение, false - урон
    bool m_is_healing_hp; // true - лечит HP, false - лечит ману

    TargetType m_target_type; 
    Condition* m_effect_to_apply; // Дополнительный эффект, накладываемый предметом

public:
    Item(sf::String name, sf::String desc, int count, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond = nullptr);

    sf::String getName() const;
    int getCount() const;

    TargetType getTargetType() const;

    sf::String getDescription() const;


    // Увеличивает количество предметов на указанную величину
    void addCount(int amount);

    void SetConditionEffect(Condition* cond);

    bool CanUse() const;

    // Применяет предмет к целям
    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);

    
};