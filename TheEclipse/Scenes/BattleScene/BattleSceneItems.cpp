#include "BattleSceneCharacter.h"

Item::Item(sf::String name, sf::String desc, int count, float value, bool is_heal, bool is_hp, TargetType target_type, Condition* cond)
    : m_name(name),
    m_description(desc),
    m_count(0), // Инициализация нулём, затем добавка через addCount с проверками
    m_damage_or_heal(value),
    m_is_healing(is_heal),
    m_is_healing_hp(is_hp),
    m_target_type(target_type),
    m_effect_to_apply(cond) {

    addCount(count);
}

sf::String Item::getName() const { return m_name; }
int Item::getCount() const { return m_count; }

TargetType Item::getTargetType() const { return m_target_type; }

sf::String Item::getDescription() const { return m_description; }

void Item::addCount(int amount) {
    int new_count = m_count + amount;

    // Защита от отрицательного количества
    if (new_count < 0) {
        m_count = 0;
    }
    // Защита от переполнения количества предметов
    else if (new_count > MAX_STACK_SIZE) {
        m_count = MAX_STACK_SIZE;
    }
    else {
        m_count = new_count;
    }
}

void Item::SetConditionEffect(Condition* cond) { m_effect_to_apply = cond; }

bool Item::CanUse() const {
    return m_count > 0;
}

//Применяет предмет от caster к целям targets
void Item::Apply(BattleSceneCharacter* caster, const std::vector<BattleSceneCharacter*>& targets) {

    // Защита от некорректных вызовов: нет кастера, нет целей или нет предметов
    if (caster == nullptr || targets.empty() || !CanUse()) return;

    m_count--;

    // Обработка предметов, действующих только на самого себя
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
    else {   // Обработка предметов, действующих на других персонажей
        for (BattleSceneCharacter* target : targets) {

            // Пропускаем мёртвых или несуществующих персонажей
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