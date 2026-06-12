#include "Enemy.h"

#include <iostream>

#include "../../NameSpaces/Textures.h"
#include "../../UIElements/Camera.h"
#include "../BattleScene/BattleScene.h"
#include "../Scene.h"
#include "Player.h"
#include "PlayerController.h"

// Конструктор класса Enemy: инициализирует базового персонажа и настраивает ИИ
// врага
Enemy::Enemy(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
             float health, CollisionController* controller, Player* player,
             std::string name, Scene* curr_scene, sf::RenderWindow* window,
             int enemy_count, int type)
    : Character(texture, frames_count, start_pos, health, controller, name),
      m_target_player(player),
      m_scene(curr_scene),
      m_window(window),
      m_enemy_count(enemy_count),
      m_enemy_type(type) {
  setSpeed(5);
  setSize();
  setSprite(texture);
  setSpeedReal(6.f);

  // Синхронизируем стартовую позицию сущности, графики и физического хитбокса
  setPosition(start_pos);
  setSpritePosition();
  setHitboxPosition(start_pos);

  // Настраиваем невидимую зону обнаружения игрока (Detection Range Rect)
  m_detection_range.setSize(sf::Vector2f(500.f, 500.f));
  m_detection_range.setFillColor(
      sf::Color(255, 0, 0, 50));  // Полупрозрачный красный цвет для отладки
  m_detection_range.setOrigin(
      sf::Vector2f(m_detection_range.getSize().x / 2.0,
                   m_detection_range.getSize().y / 2.0));  // Центрируем ориджин
  m_detection_range.setPosition(start_pos);

  // Регистрируем врага в общем менеджере коллизий
  controller->addObject("enemy", name, getHitbox().getGlobalBounds());

  // Задаем начальное состояние блуждания и выбираем случайный вектор движения
  m_enemy_state = EnemyState::WANDER;
  ChooseRandomDirection();
}

Enemy::~Enemy() {}

// Проверка: находится ли игрок в радиусе обнаружения (m_detection_range)
bool Enemy::IsPlayerInDetectionRange() {
  if (!m_target_player) return 0;

  // Перебираем все хитбоксы типа "player" и проверяем пересечение с зоной
  // обнаружения
  for (const std::pair<std::string, sf::FloatRect>& pair :
       getCollisionController()->getTypeHitBoxes("player")) {
    if (m_detection_range.getGlobalBounds().findIntersection(pair.second)) {
      return 1;  // Игрок обнаружен
    }
  }
  return 0;
}

// Ежекадровое обновление ИИ, движения, физики и анимации врага
void Enemy::Update(float time) {
  if (!m_target_player) return;

  bool isPlayerInRange = IsPlayerInDetectionRange();

  // Если враг не находится в состоянии оглушения/ожидания (IDLE)
  if (m_enemy_state != EnemyState::IDLE) {
    // Переключаемся на преследование (CHASE), если игрок вошел в зону
    // обнаружения
    if (isPlayerInRange && !m_is_chasing) {
      m_is_chasing = true;
      setState(EnemyState::CHASE);
      setSpeedReal(6.f);  // Повышаем скорость при погоне
    }
    // Переключаемся обратно на блуждание (WANDER), если игрок убежал далеко
    else if (!isPlayerInRange && m_is_chasing) {
      // Расчет Манхэттенского расстояния до игрока
      float dist_to_player =
          std::abs((*m_target_player).getPosition().x - getPosition().x) +
          std::abs((*m_target_player).getPosition().y - getPosition().y);

      if (dist_to_player > m_stop_chase_radius) {
        m_is_chasing = false;
        setState(EnemyState::WANDER);
        setSpeedReal(getSpeed());  // Возвращаем обычную скорость
      }
    }

    // Обновляем вектор движения в зависимости от текущего состояния ИИ
    if (m_is_chasing) {
      UpdateChase(time);
    } else {
      UpdateWander(time);
    }

    // Обрабатываем покадровую анимацию, перемещение и обновляем коллизии
    UpdateAnimation(time);
    ApplyMovement(time);

    setSpritePosition();
    m_detection_range.setPosition(
        getPosition());  // Привязываем зону обнаружения к координатам врага

    sf::Vector2f pos = getSprite().getPosition();
    setHitboxPosition(pos);

    // Передаем измененные координаты хитбокса врага в контроллер коллизий
    getCollisionController()->updateObject("enemy", getName(),
                                           getHitbox().getGlobalBounds());
  } else {
    // Логика состояния IDLE (таймер отдыха/оглушения после боя)
    m_idle_time -= time;
    std::cout << m_idle_time << " " << time << "\n";
    if (m_idle_time <= 0.f) {
      m_enemy_state = EnemyState::WANDER;  // Возвращаемся к ходьбе
      m_idle_time = 100.f;
    }
  }
}

// Расчет вектора движения по направлению к конкретной цели (игроку)
void Enemy::MoveTowards(sf::Vector2f target, float time) {
  sf::Vector2f direction = target - getPosition();
  float distance =
      std::sqrt(direction.x * direction.x + direction.y * direction.y);

  if (distance > 0.1f) {
    // Нормализация вектора направления
    direction.x /= distance;
    direction.y /= distance;

    sf::Vector2f velocity = direction * getSpeedReal();
    setVelocity(velocity);

    // Меняем направление взгляда/спрайта (Direction) на основе преобладающей
    // оси движения
    if (std::abs(direction.x) > std::abs(direction.y)) {
      if (direction.x > 0)
        setDirection(Direction::RIGHT);
      else
        setDirection(Direction::LEFT);
    } else {
      if (direction.y > 0)
        setDirection(Direction::DOWN);
      else
        setDirection(Direction::UP);
    }
  } else {
    setVelocity(sf::Vector2f(0.f, 0.f));
  }
}

// Применение вычисленной скорости, раздельный расчет столкновений (оси Y и X) и
// триггер боя
void Enemy::ApplyMovement(float time) {
  sf::Vector2f velocity = getVelocity() * time * 0.05f;

  // Сбор всех потенциальных объектов столкновения (стены и игрок) в общую карту
  // коллизий
  std::unordered_map<std::string, sf::FloatRect> walls =
      getCollisionController()->getTypeHitBoxes("wall");
  std::unordered_map<std::string, sf::FloatRect> player =
      getCollisionController()->getTypeHitBoxes("player");
  std::unordered_map<std::string, sf::FloatRect> collisions;

  collisions.insert(player.begin(), player.end());
  collisions.insert(walls.begin(), walls.end());

  // 1. Сдвиг и проверка столкновений по вертикали (ось Y)
  sf::Vector2f attempt = sf::Vector2f(0, velocity.y);
  Move(attempt);

  for (const std::pair<std::string, sf::FloatRect>& pair : collisions) {
    if (getHitbox().getGlobalBounds().findIntersection(pair.second)) {
      // Если столкнулись с живым игроком — инициируем пошаговый бой
      if (getHP() != 0 && pair.first == "player" &&
          m_enemy_state != EnemyState::IDLE)
        InitiateBattle();

      // Откатываем движение назад, обнуляем вертикальную скорость и меняем курс
      // блуждания
      attempt = sf::Vector2f(0, -velocity.y * 3);
      Move(attempt);
      setVelocity(sf::Vector2f(getVelocity().x, 0.f));
      ChooseRandomDirection();
      break;
    }
  }

  // 2. Сдвиг и проверка столкновений по горизонтали (ось X)
  attempt = sf::Vector2f(velocity.x, 0);
  Move(attempt);

  for (const std::pair<std::string, sf::FloatRect>& pair : collisions) {
    if (getHitbox().getGlobalBounds().findIntersection(pair.second) &&
        m_enemy_state != EnemyState::IDLE) {
      if (getHP() != 0 && pair.first == "player") InitiateBattle();

      // Откатываем движение назад, обнуляем горизонтальную скорость и меняем
      // курс блуждания
      attempt = sf::Vector2f(-velocity.x * 3, 0);
      Move(attempt);
      setVelocity(sf::Vector2f(0.f, getVelocity().y));
      ChooseRandomDirection();
      break;
    }
  }
}

// Генерация случайного направления движения (вектора) на основе тригонометрии
void Enemy::ChooseRandomDirection() {
  static std::mt19937 rng(std::random_device{}());
  static std::uniform_real_distribution<float> distribution(0.f, 1.f);

  // Выбираем случайный угол от 0 до 360 градусов (в радианах)
  float angle = distribution(rng) * 3.14159f * 2.f;
  m_wander_direction.x = std::cos(angle);
  m_wander_direction.y = std::sin(angle);

  // Обновляем направление анимации (взгляда) в зависимости от вектора
  if (std::abs(m_wander_direction.x) > std::abs(m_wander_direction.y)) {
    if (m_wander_direction.x > 0)
      setDirection(Direction::RIGHT);
    else
      setDirection(Direction::LEFT);
  } else {
    if (m_wander_direction.y > 0)
      setDirection(Direction::DOWN);
    else
      setDirection(Direction::UP);
  }
}

// Управление таймером и сменой кадров анимации в движении
void Enemy::UpdateAnimation(float time) {
  bool is_moving = (getVelocity().x != 0.f || getVelocity().y != 0.f);

  // Если враг стоит — сбрасываем анимацию на начальный кадр (покой)
  if (!is_moving) {
    if (m_current_frame != 0) {
      m_current_frame = 0;
      SetFrameByDirection(0);
    }
    return;
  }

  m_animation_timer += time;

  // Смена кадра каждые 50 условных единиц времени (зацикленный шаг)
  if (m_animation_timer >= 50) {
    m_animation_timer = 0.f;
    m_current_frame = (m_current_frame + 1) % getFramesCount();
    SetFrameByDirection(m_current_frame);
  }
}

// Подмена текстуры спрайта в зависимости от выбранного кадра и текущего
// направления взгляда
void Enemy::SetFrameByDirection(int frame) {
  switch (getDirection()) {
    case Direction::DOWN:
      setSprite(textures::slime_textures_down[frame]);
      break;
    case Direction::UP:
      setSprite(textures::slime_textures_up[frame]);
      break;
    case Direction::LEFT:
      setSprite(textures::slime_textures_left[frame]);
      break;
    case Direction::RIGHT:
      setSprite(textures::slime_textures_right[frame]);
      break;
  }
}

// Логика состояния свободного блуждания (WANDER) по таймеру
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
  BattleScene battle(m_enemy_count, m_enemy_type,
                     m_target_player->getPlayerPtr());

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
  m_scene->SceneTransitionAnimationBefore(
      *m_window, m_scene->getCameraPtr()->getView().getCenter(), 1);
  m_window->clear();
  bool won = battle.GameLoop(*m_window);
  if (won)
    setHealth(0);
  else {
    setState(EnemyState::IDLE);
    m_target_player->setHealth(0);
  }

  m_scene->isAfterAnimationNeeded = true;
  m_scene->getCameraPtr()->Update(0.f);
  m_window->setView(m_scene->getCameraPtr()->getView());
}