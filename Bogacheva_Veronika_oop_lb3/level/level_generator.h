#ifndef LEVEL_GENERATOR_H
#define LEVEL_GENERATOR_H

#define MAX_SPECIAL_CELL_DIVIDER 2
#define ENEMY_HEAL_AMOUNT 30
#define ENEMY_HEAL_COST 15
#define ENEMY_TELEPORT_COST 15
#define STATUS_TWO_CHANCE 0.10
#define STATUS_ONE_CHANCE 0.35
#define STATUS_TYPES_COUNT 4

#include <random>
#include <vector>

#include "factory.h"
#include "field.h"
#include "level_config.h"
#include "robot.h"

class LevelGenerator {
 private:
  std::mt19937 gen_;  // генератор случайных чисел

  bool IsCellOccupied(
      int x, int y, const Robot& player, const std::vector<Robot>& enemies,
      const std::vector<Robot>& friends) const;  // есть ли робот на клетке

  void SpawnImpassableCells(Field& field,
                            int count);  // спавнит непроходимые клетки

  void SpawnHardCells(Field& field,
                      int count);  // спавнит сложнопроходимые клетки

  void SpawnFactories(Field& field, std::vector<FactoryRobot>& factories,
                      const LevelConfig& config);  // спавнит фабрики

  void SpawnEnemies(Field& field, const Robot& player,
                    std::vector<Robot>& enemies,
                    const std::vector<Robot>& friends,
                    const LevelConfig& config);  // спавнит врагов

  void SpawnFriends(Field& field, const Robot& player,
                    const std::vector<Robot>& enemies,
                    std::vector<Robot>& friends,
                    const LevelConfig& config);  // спавнит друзей

  void SpawnCellStatuses(Field& field,
                         double chance_bonus);  // спавнит статусы на клетках

 public:
  LevelGenerator();  // конструктор, инициализирует рандом

  void Generate(
      const LevelConfig& config, Field& field, Robot& player,
      std::vector<Robot>& enemies, std::vector<Robot>& friends,
      std::vector<FactoryRobot>& factories);  // заполняет поле полностью
};

#endif  // LEVEL_GENERATOR_H