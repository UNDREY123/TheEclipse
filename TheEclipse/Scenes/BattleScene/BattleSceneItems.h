#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>
#include "BattleSceneCondition.h"

class BattleSceneCharacter;

class Item {
private:
    sf::String m_name;
    sf::String m_description;

    int m_count;

    float m_damage_or_heal;
    bool m_is_healing;
    bool m_is_healing_hp;

    TargetType m_target_type; 
    Condition* m_effect_to_apply;

public:
    Item(sf::String name, sf::String desc, int count, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond = nullptr);

    sf::String getName() const;
    int getCount() const;

    TargetType getTargetType() const;

    sf::String getDescription() const;

    void addCount(int amount);

    void SetConditionEffect(Condition* cond);

    bool CanUse() const;

    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);

    
};