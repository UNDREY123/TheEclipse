#include "BattleSceneCharacter.h"


void Item::Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets) {

    if (caster == nullptr || targets.empty() || !CanUse()) return;

    m_count--;

    if (m_target_type == TargetType::SELF) {
        if (m_is_healing) {
            if (m_is_healing_hp) {
                caster->setCurrentHP(caster->getRealHP() + m_damage_or_heal);
            }
            else {
                caster->setCurrentMana(caster->getRealMana() + m_damage_or_heal);
            }
        }
        else {
            caster->TakeDamage(m_damage_or_heal);
        }

        if (m_effect_to_apply) {
            caster->AddCondition(*m_effect_to_apply);
        }
    }
    else {
        for (BattleSceneCharacter* target : targets) {
            if (target == nullptr || target->isDead()) continue;

            if (m_is_healing) {
                if (m_is_healing_hp) {
                    target->setCurrentHP(target->getRealHP() + m_damage_or_heal);
                }
                else {
                    target->setCurrentMana(target->getRealMana() + m_damage_or_heal);
                }
            }
            else {
                target->TakeDamage(m_damage_or_heal);
            }

            if (m_effect_to_apply) {
                target->AddCondition(*m_effect_to_apply);
            }
        }
    }
}