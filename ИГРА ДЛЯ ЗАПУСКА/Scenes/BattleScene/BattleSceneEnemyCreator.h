#pragma once
#include <map>
#include <iostream>
#include "../../NameSpaces/Textures.h"
#include "BattleSceneEnemy.h"

struct EnemyVisuals {
    sf::Texture main_tex;
    sf::Texture mini_tex;
};

static class BattleSceneEnemyCreator {
public:
    static BattleSceneEnemy* CreateEnemy(BattleSceneEnemyType type, int level);
};
