#include "Enemy.h"
#include <iostream>
#include "PlayerController.h"
#include "../../NameSpaces/Textures.h"
#include "../BattleScene/BattleScene.h"
#include "../Scene.h"
#include "Player.h"
#include "../../UIElements/Camera.h"

Enemy::Enemy(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
    float health, CollisionController* controller, Player* player, std::string name, Scene* curr_scene = nullptr, sf::RenderWindow* window = nullptr, int enemy_count = 1, int type = 1)
    : Character(texture, frames_count, start_pos, health, controller, name), m_target_player(player), m_scene(curr_scene), m_window(window), m_enemy_count(enemy_count), m_enemy_type(type) {

    setSpeed(5);
    setSize();
    setSprite(texture);
    setSpeedReal(6.f);

    setPosition(start_pos);
    setSpritePosition();
    setHitboxPosition(start_pos);

    m_detection_range.setSize(sf::Vector2f(500.f, 500.f));
    m_detection_range.setFillColor(sf::Color(255, 0, 0, 50));
    m_detection_range.setOrigin(sf::Vector2f(m_detection_range.getSize().x/2.0, m_detection_range.getSize().y / 2.0));
    m_detection_range.setPosition(start_pos);

    controller->addObject("enemy", name, getHitbox().getGlobalBounds());
    m_enemy_state = EnemyState::WANDER;

    ChooseRandomDirection();

}   


Enemy::~Enemy() {}

bool Enemy::IsPlayerInDetectionRange() {
    if (!m_target_player) return 0;

    for (const std::pair<std::string, sf::FloatRect>& pair :
        getCollisionController()->getTypeHitBoxes("player")) {
        if (m_detection_range.getGlobalBounds().findIntersection(pair.second)) {
            return 1;
        }
    }
    return 0;

}


void Enemy::Update(float time) {
    if (!m_target_player) return;

    bool isPlayerInRange = IsPlayerInDetectionRange();
    if (m_enemy_state != EnemyState::IDLE) {
        if (isPlayerInRange && !m_is_chasing) {
            m_is_chasing = true;
            setState(EnemyState::CHASE);
            setSpeedReal(6.f);
        }
        else if (!isPlayerInRange && m_is_chasing) {
            float dist_to_player = std::abs((*m_target_player).getPosition().x - getPosition().x) + std::abs((*m_target_player).getPosition().y - getPosition().y);

            if (dist_to_player > m_stop_chase_radius) {
                m_is_chasing = false;
                setState(EnemyState::WANDER);
                setSpeedReal(getSpeed());
            }
        }

        if (m_is_chasing) {
            UpdateChase(time);
        }
        else {
            UpdateWander(time);
        }

        UpdateAnimation(time);

        ApplyMovement(time);

        setSpritePosition();
        m_detection_range.setPosition(getPosition());

        sf::Vector2f pos = getSprite().getPosition();

        setHitboxPosition(pos);

        getCollisionController()->updateObject("enemy", getName(),
            getHitbox().getGlobalBounds());
    }
    else {
        m_idle_time -= time;
        std::cout << m_idle_time<<" " << time << "\n";
        if (m_idle_time <= 0.f) {
            m_enemy_state = EnemyState::WANDER;
            m_idle_time = 100.f;
        }
    }

}

void Enemy::MoveTowards(sf::Vector2f target, float time) {
    sf::Vector2f direction = target - getPosition();
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance > 0.1f) {
        direction.x /= distance;
        direction.y /= distance;

        sf::Vector2f velocity = direction * getSpeedReal();
        setVelocity(velocity);

        if (std::abs(direction.x) > std::abs(direction.y)) {
            if (direction.x > 0) {
                setDirection(Direction::RIGHT);
            }
            else {
                setDirection(Direction::LEFT);
            }
        }
        else {
            if (direction.y > 0) {
                setDirection(Direction::DOWN);
            }
            else {
                setDirection(Direction::UP);
            }
        }
    }

    else {
        setVelocity(sf::Vector2f(0.f, 0.f));
    }
}

void Enemy::ApplyMovement(float time) {

    sf::Vector2f velocity = getVelocity() * time * 0.05f;

    std::unordered_map<std::string, sf::FloatRect> walls =
        getCollisionController()->getTypeHitBoxes("wall");

    std::unordered_map<std::string, sf::FloatRect> enemies =
        getCollisionController()->getTypeHitBoxes("enemy");

    std::unordered_map<std::string, sf::FloatRect> player =
        getCollisionController()->getTypeHitBoxes("player");

    enemies.erase(getName());

    std::unordered_map<std::string, sf::FloatRect> collisions;


    collisions.insert(player.begin(), player.end());
    collisions.insert(walls.begin(),walls.end());
    collisions.insert(enemies.begin(), enemies.end());


    sf::Vector2f attempt = sf::Vector2f(0, velocity.y);

    Move(attempt);

    for (const std::pair<std::string, sf::FloatRect>& pair :
        collisions) {
        if (getHitbox().getGlobalBounds().findIntersection(pair.second)) {
            if (getHP()!=0 && pair.first == "player" && m_enemy_state!=EnemyState::IDLE) InitiateBattle();
            attempt = sf::Vector2f(0, -velocity.y * 3);
            Move(attempt);
            setVelocity(sf::Vector2f(getVelocity().x, 0.f));
            ChooseRandomDirection();
            break;
        }
    }

    attempt = sf::Vector2f(velocity.x, 0);
    Move(attempt);

    for (const std::pair<std::string, sf::FloatRect>& pair :
        collisions) {
        if (getHitbox().getGlobalBounds().findIntersection(pair.second) && m_enemy_state != EnemyState::IDLE) {
            if (getHP() != 0 && pair.first == "player") InitiateBattle();
            attempt = sf::Vector2f(-velocity.x * 3, 0);
            Move(attempt);
            setVelocity(sf::Vector2f(0.f, getVelocity().y));
            ChooseRandomDirection();
            break;
        }
    }


}

void Enemy::ChooseRandomDirection() {

    static std::mt19937 rng(std::random_device{}());
    static std::uniform_real_distribution<float> distribution(0.f, 1.f);

    float angle = distribution(rng) * 3.14159f * 2.f;
    m_wander_direction.x = std::cos(angle);
    m_wander_direction.y = std::sin(angle);

   if (std::abs(m_wander_direction.x) > std::abs(m_wander_direction.y)) {
        if (m_wander_direction.x > 0) {
            setDirection(Direction::RIGHT);
        }
        else {
            setDirection(Direction::LEFT);
        }
    }
    else {
        if (m_wander_direction.y > 0) {
            setDirection(Direction::DOWN);
        }
        else {
            setDirection(Direction::UP);
        }
    }
}

void Enemy::UpdateAnimation(float time) {
    bool is_moving = (getVelocity().x != 0.f || getVelocity().y != 0.f);

    if (!is_moving) {
        if (m_current_frame != 0) {
            m_current_frame = 0;
            SetFrameByDirection(0);
        }
        return;
    }

    m_animation_timer +=  time;

    if (m_animation_timer >= 50) {
        m_animation_timer = 0.f;
        m_current_frame = (m_current_frame + 1) % getFramesCount();
        SetFrameByDirection(m_current_frame);
    }
}

void Enemy::SetFrameByDirection(int frame) {
    switch (getDirection()) {
    case Direction::DOWN:
        setSprite(textures::player_textures_down[frame]);
        break;
    case Direction::UP:
        setSprite(textures::player_textures_up[frame]);
        break;
    case Direction::LEFT:
        setSprite(textures::player_textures_left[frame]);
        break;
    case Direction::RIGHT:
        setSprite(textures::player_textures_right[frame]);
        break;
    }
}

void Enemy::UpdateWander(float time) {
    setState(EnemyState::WANDER);
    m_wander_timer += time * 0.1f; 

    if (m_wander_timer >= m_wander_duration) {
        ChooseRandomDirection();
        m_wander_timer = 0.f;

        static std::mt19937 rng(std::random_device{}());
        static std::uniform_real_distribution<float> dist(0.f, 1.f);

        m_wander_duration = dist(rng) * 4.f + 30.f;
        if (m_wander_duration < 1.f) m_wander_duration = 1.f;
    }

    sf::Vector2f velocity = m_wander_direction * getSpeedReal();
    setVelocity(velocity);
}

void Enemy::UpdateChase(float time) {

    MoveTowards(m_target_player->getPosition(), time);
}

void Enemy::setState(EnemyState state) { m_enemy_state = state; }

void Enemy::setCurrentFrame(int current_frame) {
    m_current_frame = current_frame;
}   

EnemyState Enemy::getState() const { return m_enemy_state; }

int Enemy::getCurrentFrame() const { return m_current_frame; }

void Enemy::InitiateBattle() {

    BattleScene battle(m_enemy_count,m_enemy_type, m_target_player->getPlayerPtr());

    battle.isAfterAnimationNeeded = true;

    m_scene->getCameraPtr()->SetZoom(0.4f);
    sf::Vector2f pos = m_target_player->getPosition();
    m_scene->getCameraPtr()->setPosition(pos);

    sf::Clock clock;

    while (!m_scene->getCameraPtr()->isZoomDone()) {
        float time = clock.getElapsedTime().asMicroseconds();
        clock.restart();
        time /= 9000;
        m_scene->getCameraPtr()->Update(time);
        m_window->setView(m_scene->getCameraPtr()->getView());
        m_window->clear();
        m_scene->DrawWindowNEW(*m_window);
        m_window->display();
    }
    m_scene->SceneTransitionAnimationBefore(*m_window, m_scene->getCameraPtr()->getView().getCenter(), 1);
    m_window->clear();
    bool won = battle.GameLoop(*m_window);
    if (won) setHealth(0);
    else setState(EnemyState::IDLE);
    m_scene->isAfterAnimationNeeded = true;
    m_scene->getCameraPtr()->Update(0.f);
    m_window->setView(m_scene->getCameraPtr()->getView());
   
}