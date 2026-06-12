#pragma once
#include "../Scenes/BattleScene/BattleSceneSkills.h"
#include "Conditions.h"

namespace skills {

inline Skill meditation(L"Медитация", L"Восстанавливает ману", 0.f, 25.f, true,
                        false, TargetType::SELF);

inline Skill prayer(L"Молитва", L"Восстанавливает здоровье", 20.f, 50.f, true,
                    true, TargetType::SELF);

inline Skill small_regeneration(L"Малая регенирация",
                                L"Лечит здоровье некоторое время", 30.f, 0.f,
                                true, false, TargetType::SELF);
inline Skill big_regeneration(L"Большая регенирация",
                              L"Лечит здоровье некоторое время", 60.f, 0.f,
                              true, false, TargetType::SELF);

inline Skill fury_of_blows(L"Шквал ударов", L"Наносит урон всем врагам", 40.f,
                           75.f, false, false, TargetType::ALL);

inline Skill fire_ball(L"Огненный шар", L"Поджигает одного врага", 20.f, 40.f,
                       false, false, TargetType::SINGLE);

inline Skill freeze_wave(L"Волна холода", L"Замораживает всех врагов", 50.f,
                         30.f, false, false, TargetType::ALL);

inline Skill tough_up(L"Закалка", L"Увеличивает силу атаки", 25.f, 0.f, true,
                      false, TargetType::SELF);

inline Skill heavy_hit(L"Тяжёлый удар", L"С силой поражает одну цель", 50.f,
                       100.f, false, false, TargetType::SINGLE);

static void setSkills() {
  small_regeneration.SetConditionEffect(&conditions::small_hp_regeneration);
  big_regeneration.SetConditionEffect(&conditions::big_hp_regeneration);

  fire_ball.SetConditionEffect(&conditions::burn);
  freeze_wave.SetConditionEffect(&conditions::freeze);

  tough_up.SetConditionEffect(&conditions::attack_buff);
  heavy_hit.SetConditionEffect(&conditions::stun);
}
}  // namespace skills
