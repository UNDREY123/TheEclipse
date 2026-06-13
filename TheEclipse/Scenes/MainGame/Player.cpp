#include "Player.h"

#include "../../NameSpaces/Textures.h"
#include "PlayerController.h"

// Конструктор класса Player с инициализацией базового класса Character
Player::Player(sf::Texture& texture, int frames_count, sf::Vector2f start_pos,
               float health, CollisionController* controller, std::string name,
               MainGame* scene, sf::RenderWindow* window)
    : Character(texture, frames_count, start_pos, health, controller, name) {
  setSize();           // Установка размеров сущности
  setSprite(texture);  // Привязка базовой текстуры к спрайту
  m_scene = scene;     // Сохранение указателя на текущую игровую сцену
  m_window = window;   // Сохранение указателя на окно отрисовки

  // Связываем игрока с синглтоном контроллера ввода
  m_controller = PlayerController::getPlayerController();
  m_battle_player = new BattleScenePlayer(
      "Игрок", "Player", 100.f, 100.f, 50.f, 50.f, 20.f, 100.f, 100.f, 20.f,
      20.f, 0.10f, 1.2f, 1, sf::Vector2f(0.f, 0.f), textures::player_mini, 100,
      0);
}

// Деструктор класса
Player::~Player() { delete m_battle_player; }

// Проверка взаимодействия с объектами перед игроком (создание невидимого
// сенсора)
std::vector<std::string> Player::checkInteraction(
    CollisionController* collisionCtrl, std::string targetType) {
  std::vector<std::string> collidedNames;

  // Получаем текущие границы спрайта и его позицию
  sf::FloatRect playerBounds = this->getSprite().getGlobalBounds();
  sf::Vector2f pos = playerBounds.position;
  sf::Vector2f size = {32.0f,
                       32.0f};  // Размер зоны проверки interaction-триггера

  // Сдвигаем зону проверки (сенсор) вперед в зависимости от того, куда смотрит
  // игрок
  Direction direction = getDirection();
  switch (direction) {
    case Direction::UP:
      pos.y -= size.y;  // Смещение сенсора выше игрока
      break;
    case Direction::DOWN:
      pos.y += playerBounds.size.y;  // Смещение сенсора ниже игрока
      break;
    case Direction::LEFT:
      pos.x -= size.x;  // Смещение сенсора левее игрока
      break;
    case Direction::RIGHT:
      pos.x += playerBounds.size.x;  // Смещение сенсора правее игрока
      break;
  }

  // Создаем прямоугольник сенсора взаимодействия
  sf::FloatRect sensorRect(pos, size);

  // Получаем список всех хитбоксов искомого типа (например, "enter" или "npc")
  auto targetObjects = collisionCtrl->getTypeHitBoxes(targetType);

  // Проверяем пересечение нашего сенсора с хитбоксами из списка
  for (const auto& [name, hitbox] : targetObjects) {
    if (sensorRect.findIntersection(hitbox)) {
      collidedNames.push_back(
          name);  // Добавляем имя объекта, с которым пересеклись
    }
  }

  return collidedNames;
}

// Ежекадровое обновление состояния, логики движения и анимации игрока
void Player::Update(float time) {
  // Сбрасываем состояние в IDLE (покой), если контроллер не изменит его на
  // WALK/RUN
  m_state = State::IDLE;

  // Передаем управление в PlayerController для обработки ввода клавиатуры и
  // физики
  m_controller->controllPlayer(this, time);

  // Динамически корректируем скорость в зависимости от состояния движения
  if (m_state == State::RUN) {
    setSpeedReal(getSpeed() * 2);  // Удваиваем скорость при беге
  } else if (m_state == State::WALK) {
    setSpeedReal(getSpeed());  // Обычная скорость ходьбы
  }

  // Машина состояний для анимации спрайтов в зависимости от направления взгляда
  switch (getDirection()) {
    case Direction::DOWN:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(
            textures::player_textures_down[0]);  // Спрайт покоя лицом вниз
      } else {
        delta_time += time;
        // Скорость смены кадров зависит от текущей физической скорости
        // персонажа
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount())
            m_current_frame = 0;  // Зацикливание анимации
          setSprite(textures::player_textures_down[m_current_frame]);
        }
      }
      break;

    case Direction::UP:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(
            textures::player_textures_up[0]);  // Спрайт покоя спиной (вверх)
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_up[m_current_frame]);
        }
      }
      break;

    case Direction::LEFT:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(
            textures::player_textures_left[0]);  // Спрайт покоя боком влево
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_left[m_current_frame]);
        }
      }
      break;

    case Direction::RIGHT:
      if (m_state == State::IDLE) {
        delta_time = 0;
        m_current_frame = 0;
        setSprite(
            textures::player_textures_right[0]);  // Спрайт покоя боком вправо
      } else {
        delta_time += time;
        if (delta_time >= 30 / getSpeedReal()) {
          m_current_frame += 1;
          delta_time = 0;
          if (m_current_frame == getFramesCount()) m_current_frame = 0;
          setSprite(textures::player_textures_right[m_current_frame]);
        }
      }
      break;

    default:
      break;
  }

  // Синхронизация позиций графики и физического хитбокса коллизий
  setSpritePosition();
  sf::Vector2f pos = getSprite().getPosition();
  setHitboxPosition(pos);

  // Обновляем глобальные координаты хитбокса игрока в общем менеджере коллизий
  getCollisionController()->updateObject("player", "player",
                                         getHitbox().getGlobalBounds());
}

// Сеттеры и геттеры для управления состояниями и кадрами анимации
void Player::setState(State state) { m_state = state; }

void Player::setCurrentFrame(int current_frame) {
  m_current_frame = current_frame;
}

State Player::getState() const { return m_state; }

int Player::getCurrentFrame() const { return m_current_frame; }