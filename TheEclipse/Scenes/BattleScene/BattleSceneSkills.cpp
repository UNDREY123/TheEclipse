#include "BattleSceneSkills.h"
#include "BattleSceneCharacter.h"

Skill::Skill(sf::String name, sf::String desc, float mana, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond)
    : m_name(name),
    m_description(desc),
    m_mana_cost(mana),
    m_damage_or_heal(value),
    m_is_healing(is_heal),
    m_is_healing_hp(is_hp),
    m_target_type(target_type),
    m_effect_to_apply(cond) {
}

// Устанавливает дополнительный эффект навыка
void Skill::SetConditionEffect(Condition* cond) {
    m_effect_to_apply = cond;
}

sf::String Skill::getName() const { return m_name; }
sf::String Skill::getDescription() const { return m_description; }
float Skill::getManaCost() const { return m_mana_cost; }
TargetType Skill::getTargetType() const { return m_target_type; }

//Проверяет, может ли caster применить навык
bool Skill::CanCast(BattleSceneCharacter* caster) {
    return caster->getRealMana() >= m_mana_cost;
}

//Применяет навык от caster к целям targets
void Skill::Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets) {

    if (caster == nullptr || targets.empty() || !CanCast(caster)) return;

    caster->setCurrentMana(caster->getRealMana() - m_mana_cost);

    // Обработка навыков, действующих только на самого себя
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
    else { // Обработка навыков, действующих на других персонажей

        for (BattleSceneCharacter* target : targets) {

            if (target == nullptr || target->isDead()) continue;

            if (m_effect_to_apply) {
                target->AddCondition(*m_effect_to_apply);
            }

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
        }
    }
}

