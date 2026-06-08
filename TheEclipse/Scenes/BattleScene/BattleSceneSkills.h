#pragma once

#include <string>
#include <vector>
#include <optional>
#include <iostream>
#include "BattleSceneCondition.h"

class BattleSceneCharacter;

class Skill {
protected:
    sf::String m_name;
    sf::String m_description;
    float m_mana_cost;
    float m_damage_or_heal;
    bool m_is_healing;
    bool m_is_healing_hp;


    TargetType m_target_type;
    Condition* m_effect_to_apply;

public:
    Skill(sf::String name, sf::String desc, float mana, float value, bool is_heal,bool is_hp, TargetType target_type, Condition* cond = nullptr)
        : m_name(name), m_description(desc), m_mana_cost(mana), m_damage_or_heal(value), m_is_healing(is_heal), m_is_healing_hp(is_hp), m_target_type(target_type), m_effect_to_apply(cond){
    }

    void SetConditionEffect(Condition* cond) {
        m_effect_to_apply = cond;
    }

    sf::String getName() const { return m_name; }
    sf::String getDescription() const { return m_description; }
    float getManaCost() const { return m_mana_cost; }
    TargetType getTargetType() const { return m_target_type; }

    bool CanCast(BattleSceneCharacter* caster);

    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);


};
