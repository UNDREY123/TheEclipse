# Затмение

- KirillSuZobros (Кирилл Сунцов ИТ-11)
- UNDREY123 (Андрей Чувызгалов ИТ-11)

## Введение

RPG игра про борьбу с монстрами и поднятие уровня. Была написана на C++.

## Файлы

```
.
├── TheEclipse
│   ├── Fonts
│   │   ├── PressStart2P-Regular.ttf
│   ├── Locations
│   │   ├── test.txt
│   ├── NameSpaces
│   │   ├── Conditions.h
│   │   ├── Fonts.h
│   │   ├── Items.h
│   │   ├── Rewards.h
│   │   ├── Skills.h
│   │   ├── Textures.h
│   ├── Scenes
│   │   ├── BattleScene
│   │   │   ├── BattleScene.cpp
│   │   │   ├── BattleScene.h
│   │   │   ├── BattleSceneCharacter.cpp
│   │   │   ├── BattleSceneCharacter.h
│   │   │   ├── BattleSceneCondition.h
│   │   │   ├── BattleSceneEnemy.cpp
│   │   │   ├── BattleSceneEnemy.h
│   │   │   ├── BattleSceneEnemyCreator.cpp
│   │   │   ├── BattleSceneEnemyCreator.h
│   │   │   ├── BattleSceneItems.cpp
│   │   │   ├── BattleSceneItems.h
│   │   │   ├── BattleScenePlayer.cpp
│   │   │   ├── BattleScenePlayer.h
│   │   │   ├── BattleSceneSkills.cpp
│   │   │   ├── BattleSceneSkills.h
│   │   ├── MainGame
│   │   │   ├── Character.cpp
│   │   │   ├── Character.h
│   │   │   ├── CollisionController.cpp
│   │   │   ├── CollisionController.h
│   │   │   ├── Enemy.cpp
│   │   │   ├── Enemy.h
│   │   │   ├── MainGame.cpp
│   │   │   ├── MainGame.h
│   │   │   ├── Player.cpp
│   │   │   ├── Player.h
│   │   │   ├── PlayerController.cpp
│   │   │   ├── PlayerController.h
│   │   │   ├── Wall.cpp
│   │   │   ├── Wall.h
│   │   ├── MainMenu
│   │   │   ├── MainMenu.cpp
│   │   │   ├── MainMenu.h
│   │   ├── RewardScene
│   │   │   ├── RewardScene.cpp
│   │   │   ├── RewardScene.h
│   │   ├── Scene.cpp
│   │   ├── Scene.h
│   ├── sprites
│   ├── UIElements
│   │   ├── BattleButton.h
│   │   ├── Button.cpp
│   │   ├── Button.h
│   │   ├── Camera.cpp
│   │   ├── Camera.h
│   │   ├── FloatingText.h
│   │   ├── ItemButton.h
│   │   ├── SkillButton.h
│   ├── APT
│   ├── APT2
│   ├── main.cpp
│   ├── TheEclipse.sln
│   ├── TheEclipse.vcxproj
│   ├── TheEclipse.vcxproj.filters
│   ├── TheEclipse.vcxproj.user
├── ИГРА ДЛЯ ЗАПУСКА
├── .gitattributes
├── .gitignore
└── README.md
```

## Роль KirillSuZobros в проекте
Реализовал Класс сцен, боевую сцену, боевое поведение игрока и врагов, главное меню.

## Роль UNDREY123 в проекте
Реализовал систему локаций, выгрузку и загрузку игровых объектов и взаимодействие с объектами.

## Пример вывода
Главное меню
<img width="1920" height="1127" alt="res2" src="https://github.com/user-attachments/assets/94bd0e75-88ff-42cf-9276-ff51d1ab3e1f" />
Боевая сцена
<img width="1920" height="1092" alt="res1" src="https://github.com/user-attachments/assets/182cd985-720d-460c-9f4f-afbb389bdbae" />

## Установка

Скачайте все файлы, затем откройте папку "ИГРА ДЛЯ ЗАПУСКА" и запустите "TheEclipse.exe"

## Как играть?

Ваша задача - ходить по карте и побеждать врагов, повышая свой уровеь. Управление осуществляется через клавиши клавиатуры и мышку.

## Фидбэк

Нашли ошибку? Напишите о ней в Issues в репозитории
