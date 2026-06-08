#pragma once
#include <string>
#include <unordered_map>
#include <string>   
#include <unordered_map>
#include <random>

#include "Character.h"

class Scene;
class Player;
class MainGame;

enum class EnemyState { IDLE,WANDER,CHASE };

class Enemy : public Character {
private:
    int m_current_frame = 0;
    int m_frames_count = 5;
    float delta_time = 0;
    float m_idle_time = 100.f;
    EnemyState m_enemy_state = EnemyState::WANDER;
    sf::RectangleShape m_detection_range;

    float m_wander_timer = 0;
    float m_wander_duration = 150.f;
    sf::Vector2f m_wander_direction;


    Scene* m_scene = nullptr;
    sf::RenderWindow* m_window = nullptr;


    Player* m_target_player;
    float m_stop_chase_radius = 1000.f;
    bool m_is_chasing = 0;

    float m_animation_timer = 0;
    float m_animation_speed = 0;

    EnemyState m_previous_state;
    Direction m_previous_direction;

    bool IsPlayerInDetectionRange();

    int m_enemy_count = 1;
    int m_enemy_type = 1;


public:
    Enemy() = delete;

    Enemy(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
        float health, CollisionController* controller, Player* player, std::string name, Scene* curr_scene, sf::RenderWindow* window, int enemy_count, int type);

    ~Enemy();

    Direction m_last_state = Direction::DOWN;

    void Update(float time) override;

    void setState(EnemyState state);
    void setCurrentFrame(int current_frame);

    void MoveTowards(sf::Vector2f target, float time);
    void ApplyMovement(float time);
    void ChooseRandomDirection();
    void UpdateAnimation(float time);
    void UpdateWander(float time);
    void UpdateChase(float time);


    int getCurrentFrame() const;
    sf::RectangleShape& getDetectionRange() { return m_detection_range; };
    EnemyState getState() const;

    void SetFrameByDirection(int frame);

    void InitiateBattle();

};