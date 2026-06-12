#pragma once
#include "../Scenes/BattleScene/BattleSceneItems.h"
#include "../NameSpaces/Conditions.h"

namespace items {

inline Item health_potion(L"Зелье лечения",
                          L"Восстанавливает 50 очков здоровья", 0, 50.f, true,
                          true, TargetType::SELF);
inline Item mana_potion(L"Зелье маны", L"Восстанавливает 30 очков маны", 0,
                        30.f, true, false, TargetType::SELF);
inline Item bomb(L"Бомба", L"Наносит урон одному врагу", 0, 100.f, false, false,
                 TargetType::SINGLE);
inline Item swiftness_potion(L"Зелье скорости",
                             L"Увеличивает параметр скорости", 0, 0.f, false,
                             false, TargetType::SELF);

static void setItems() {
  bomb.SetConditionEffect(&conditions::burn);
  swiftness_potion.SetConditionEffect(&conditions::speed_buff);
}
}  // namespace items