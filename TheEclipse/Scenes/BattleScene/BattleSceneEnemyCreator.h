#pragma once
#include <map>
#include <iostream>
#include "../../NameSpaces/Textures.h"
#include "BattleSceneEnemy.h"

struct EnemyVisuals {
    sf::Texture main_tex;
    sf::Texture mini_tex;
};

// Статический класс-создатель врагов
// Используется для создания объектов врагов разных типов
//Класс статический - все методы вызываются без создания экземпляра

static class BattleSceneEnemyCreator {
public:

    //Создаёт врага указанного типа с заданным уровнем
    static BattleSceneEnemy* CreateEnemy(BattleSceneEnemyType type, int level);
};
