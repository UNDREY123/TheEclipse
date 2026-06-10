#pragma once
#include "../Scenes/BattleScene/BattleSceneCondition.h"

namespace conditions {
    
    inline Condition burn;

    inline Condition small_hp_regeneration;
    inline Condition big_hp_regeneration;

    inline Condition small_mana_regeneration;
    inline Condition big_mana_regeneration;

    inline Condition freeze;
    inline Condition stun;

    inline Condition attack_buff;
    inline Condition speed_buff;
    inline Condition defence_buff;
    inline Condition defence_buff_instant;


    static void setConditions() {

        freeze.m_name = L"Заморозка";
        freeze.duration = 3;
        freeze.m_dot_damage = 5.f;
        freeze.m_type = ConditionType::DEBUFF;

        stun.m_name = L"Оглушение";
        stun.duration = 1;
        stun.m_speed_mult = 0.1f;
        stun.m_type = ConditionType::DEBUFF;

        burn.m_name = L"Поджог";
        burn.duration = 3;
        burn.m_dot_damage = 10.f;
        burn.m_type = ConditionType::DEBUFF;

        small_hp_regeneration.m_name = L"Малая регенирация";
        small_hp_regeneration.duration = 3;
        small_hp_regeneration.m_hot_healing = 20.f;
        small_hp_regeneration.m_type = ConditionType::BUFF;

        big_hp_regeneration.m_name = L"Большая регенирация";
        big_hp_regeneration.duration = 3;
        big_hp_regeneration.m_hot_healing = 100.f;
        big_hp_regeneration.m_type = ConditionType::BUFF;

        small_mana_regeneration.m_name = L"Малая регенирация Маны";
        small_mana_regeneration.duration = 3;
        small_mana_regeneration.m_mana_hot_healing = 20.f;
        small_mana_regeneration.m_type = ConditionType::BUFF;

        big_mana_regeneration.m_name = L"Большая регенирация Маны";
        big_mana_regeneration.duration = 3;
        big_mana_regeneration.m_mana_hot_healing = 100.f;
        big_mana_regeneration.m_type = ConditionType::BUFF;

        attack_buff.m_name = L"Мощь";
        attack_buff.duration = 2;
        attack_buff.m_attack_mult = 1.25f;
        attack_buff.m_type = ConditionType::BUFF;

        speed_buff.m_name = L"Быстрота";
        speed_buff.duration = 2;
        speed_buff.m_speed_mult = 1.25f;
        speed_buff.m_type = ConditionType::BUFF;

        defence_buff.m_name = L"Оборона";
        defence_buff.duration = 2;
        defence_buff.m_defence_mult = 1.25f;
        defence_buff.m_type = ConditionType::BUFF;

        defence_buff_instant.m_name = L"Зашита";
        defence_buff_instant.duration = 1;
        defence_buff_instant.m_defence_mult = 1.5f;
        defence_buff_instant.m_type = ConditionType::BUFF;
    }
}
