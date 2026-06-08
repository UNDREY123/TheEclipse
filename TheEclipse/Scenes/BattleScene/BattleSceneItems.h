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
    Item(sf::String name, sf::String desc, int count, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond = nullptr)
        : m_name(name), m_description(desc), m_count(count), m_damage_or_heal(value), m_is_healing(is_heal), m_is_healing_hp(is_hp), m_target_type(target_type), m_effect_to_apply(cond) {
    }

    sf::String getName() const { return m_name; }
    int getCount() const { return m_count; }

    TargetType getTargetType() const { return m_target_type; }

    sf::String getDescription() const { return m_description; }

    void addCount(int amount) { m_count += amount; }

    void SetConditionEffect(Condition* cond) { m_effect_to_apply = cond; }

    bool CanUse() const {
        return m_count > 0;
    }

    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);

    
};