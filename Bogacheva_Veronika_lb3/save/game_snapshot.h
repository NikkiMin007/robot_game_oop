#ifndef GAME_SNAPSHOT_H
#define GAME_SNAPSHOT_H

#include <vector>

#include "cell.h"
#include "iability.h"
#include "istatus.h"
#include "level_config.h"

enum class GameModeType {
  Fixed = 0,
  Random = 1,
  Endless = 2
};  // режим игры для сохранения

// структура-снимок, в которой лежит все состояние игры для записи в файл
struct GameSnapshot {
  struct CellData {  // данные одной клетки
    Passability type = Passability::Normal;
    bool explored = false;
    std::vector<StatusType> statuses;
  };

  struct FactoryData {  // данные одной фабрики
    int x = 0;
    int y = 0;
    int spawn_time = 1;
    int current_timer = 1;
  };

  struct AbilityData {  // данные способности (тип и уровень прокачки)
    AbilityType type = AbilityType::Heal;
    int upgrade_level = 0;
  };

  struct StatusData {  // данные статуса (тип и остаток значения)
    StatusType type = StatusType::Slow;
    int value = 1;
  };

  struct RobotData {  // все данные одного робота
    RobotStats stats{};
    int health = 1;
    int energy = 0;
    int experience = 0;
    int level = 1;
    int x = 0;
    int y = 0;
    int current_ap = 1;
    std::vector<AbilityData> abilities;
    std::vector<StatusData> statuses;
  };

  GameModeType mode = GameModeType::Fixed;  // выбранный режим
  int current_level = 0;                    // текущий уровень (с нуля)
  int current_turn_speed = 1;               // остаток очков хода
  int field_width = 10;                     // ширина поля
  int field_lenght = 10;                    // длина поля

  std::vector<CellData> cells;         // все клетки поля
  std::vector<FactoryData> factories;  // все фабрики
  RobotData player;                    // игрок
  std::vector<RobotData> enemies;      // враги
  std::vector<RobotData> friends;      // союзники
};

#endif  // GAME_SNAPSHOT_H