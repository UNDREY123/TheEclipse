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
    Skill(sf::String name, sf::String desc, float mana, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond = nullptr);

    void SetConditionEffect(Condition* cond);

    sf::String getName() const;
    sf::String getDescription() const;
    float getManaCost() const;
    TargetType getTargetType() const;

    bool CanCast(BattleSceneCharacter* caster);

    void Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets);


};
