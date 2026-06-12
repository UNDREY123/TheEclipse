#pragma once
#include "Items.h"

namespace rewards {

inline std::vector<Item*> potions = {&items::health_potion,
                                     &items::mana_potion};
inline std::vector<Item*> rare = {&items::swiftness_potion, &items::bomb};

static void setRewards() {}
}  // namespace rewards