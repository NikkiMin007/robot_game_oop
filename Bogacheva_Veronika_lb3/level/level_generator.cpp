#include "level_generator.h"

#include <memory>
#include <utility>

#include "heal.h"
#include "teleport.h"

LevelGenerator::LevelGenerator() : gen_(std::random_device{}()) {}

bool LevelGenerator::IsCellOccupied(int x, int y, const Robot& player,
                                    const std::vector<Robot>& enemies,
                                    const std::vector<Robot>& friends) const {
  if (player.GetX() == x && player.GetY() == y) {
    return true;
  }
  for (const auto& friend_r : friends) {
    if (friend_r.GetX() == x && friend_r.GetY() == y) {
      return true;
    }
  }
  for (const auto& enemy : enemies) {
    if (enemy.GetX() == x && enemy.GetY() == y) {
      return true;
    }
  }
  return false;
}

void LevelGenerator::Generate(const LevelConfig& config, Field& field,
                              Robot& player, std::vector<Robot>& enemies,
                              std::vector<Robot>& friends,
                              std::vector<FactoryRobot>& factories) {
  player.SetX(0);
  player.SetY(0);

  SpawnImpassableCells(field, config.impassable_cell);
  SpawnHardCells(field, config.hard_cell);
  SpawnFactories(field, factories, config);
  SpawnEnemies(field, player, enemies, friends, config);
  SpawnCellStatuses(field, config.status_chance_bonus);
  SpawnFriends(field, player, enemies, friends, config);
}

void LevelGenerator::SpawnImpassableCells(Field& field, int count) {
  int max_cells =
      field.GetLenght() * field.GetWidth() / MAX_SPECIAL_CELL_DIVIDER;
  if (count >= max_cells) {
    count = max_cells;
  } else if (count < 0) {
    count = 0;
  }

  std::uniform_int_distribution<int> distX(0, field.GetWidth() - 1);
  std::uniform_int_distribution<int> distY(0, field.GetLenght() - 1);

  int spawned = 0;
  while (spawned < count) {
    int rand_X = distX(gen_);
    int rand_Y = distY(gen_);

    if ((rand_Y == 0 && rand_X == 0) ||
        !field.GetCell(rand_X, rand_Y).IsPassable()) {
      continue;
    }
    field.GetCell(rand_X, rand_Y).SetType(Passability::Impassable);
    spawned++;
  }
}

void LevelGenerator::SpawnHardCells(Field& field, int count) {
  int max_cells =
      field.GetLenght() * field.GetWidth() / MAX_SPECIAL_CELL_DIVIDER;
  if (count >= max_cells) {
    count = max_cells;
  } else if (count < 0) {
    count = 0;
  }

  std::uniform_int_distribution<int> distX(0, field.GetWidth() - 1);
  std::uniform_int_distribution<int> distY(0, field.GetLenght() - 1);

  int spawned = 0;
  while (spawned < count) {
    int rand_X = distX(gen_);
    int rand_Y = distY(gen_);

    if (field.GetCell(rand_X, rand_Y).GetType() == Passability::Normal) {
      field.GetCell(rand_X, rand_Y).SetType(Passability::Hard);
      spawned++;
    }
  }
}

void LevelGenerator::SpawnFactories(Field& field,
                                    std::vector<FactoryRobot>& factories,
                                    const LevelConfig& config) {
  std::uniform_int_distribution<int> distX(0, field.GetWidth() - 2);
  std::uniform_int_distribution<int> distY(0, field.GetLenght() - 2);

  int spawned = 0;
  while (spawned < config.count_factories) {
    int rx = distX(gen_);
    int ry = distY(gen_);

    if (rx == 0 && ry == 0) {
      continue;
    }

    bool all_normal =
        field.GetCell(rx, ry).GetType() == Passability::Normal &&
        field.GetCell(rx + 1, ry).GetType() == Passability::Normal &&
        field.GetCell(rx, ry + 1).GetType() == Passability::Normal &&
        field.GetCell(rx + 1, ry + 1).GetType() == Passability::Normal;

    bool all_hard =
        field.GetCell(rx, ry).GetType() == Passability::Hard &&
        field.GetCell(rx + 1, ry).GetType() == Passability::Hard &&
        field.GetCell(rx, ry + 1).GetType() == Passability::Hard &&
        field.GetCell(rx + 1, ry + 1).GetType() == Passability::Hard;

    if (all_normal || all_hard) {
      field.GetCell(rx, ry).SetType(Passability::Factory);
      field.GetCell(rx + 1, ry).SetType(Passability::Factory);
      field.GetCell(rx, ry + 1).SetType(Passability::Factory);
      field.GetCell(rx + 1, ry + 1).SetType(Passability::Factory);

      factories.push_back(FactoryRobot(rx, ry, config.spawn_rate_factory));
      spawned++;
    }
  }
}

void LevelGenerator::SpawnEnemies(Field& field, const Robot& player,
                                  std::vector<Robot>& enemies,
                                  const std::vector<Robot>& friends,
                                  const LevelConfig& config) {
  std::uniform_int_distribution<int> distX(0, field.GetWidth() - 1);
  std::uniform_int_distribution<int> distY(0, field.GetLenght() - 1);

  int spawned = 0;
  while (spawned < config.count_enemies) {
    int rand_X = distX(gen_);
    int rand_Y = distY(gen_);

    if (field.GetCell(rand_X, rand_Y).IsPassable() &&
        !IsCellOccupied(rand_X, rand_Y, player, enemies, friends)) {
      Robot new_enemy(config.enemy_stats, RobotType::Enemy);
      new_enemy.SetX(rand_X);
      new_enemy.SetY(rand_Y);
      new_enemy.ApplyStartingRank(config.enemy_start_rank);

      if ((rand_X + rand_Y) % 2 == 0) {
        new_enemy.AddAbility(
            std::make_unique<Heal>(ENEMY_HEAL_AMOUNT, ENEMY_HEAL_COST));
      } else {
        new_enemy.AddAbility(
            std::make_unique<Teleport>(field, ENEMY_TELEPORT_COST));
      }

      enemies.push_back(std::move(new_enemy));
      spawned++;
    }
  }
}

void LevelGenerator::SpawnFriends(Field& field, const Robot& player,
                                  const std::vector<Robot>& enemies,
                                  std::vector<Robot>& friends,
                                  const LevelConfig& config) {
  std::uniform_int_distribution<int> distX(0, field.GetWidth() - 1);
  std::uniform_int_distribution<int> distY(0, field.GetLenght() - 1);

  int spawned = 0;
  while (spawned < config.count_friend) {
    int rand_X = distX(gen_);
    int rand_Y = distY(gen_);

    if (field.GetCell(rand_X, rand_Y).IsPassable() &&
        !IsCellOccupied(rand_X, rand_Y, player, enemies, friends)) {
      Robot new_friend(config.friend_stats, RobotType::Friend);
      new_friend.SetX(rand_X);
      new_friend.SetY(rand_Y);

      friends.push_back(std::move(new_friend));
      spawned++;
    }
  }
}

void LevelGenerator::SpawnCellStatuses(Field& field, double chance_bonus) {
  std::uniform_real_distribution<double> dist_chance(0.0, 1.0);
  std::uniform_int_distribution<int> dist_type(0, STATUS_TYPES_COUNT - 1);

  double two_chance = STATUS_TWO_CHANCE + chance_bonus;
  double one_chance = STATUS_ONE_CHANCE + chance_bonus;

  for (int y = 0; y < field.GetLenght(); ++y) {
    for (int x = 0; x < field.GetWidth(); ++x) {
      if (!field.GetCell(x, y).IsPassable()) {
        continue;
      }

      double chance = dist_chance(gen_);
      int status_count = 0;

      if (chance < two_chance) {
        status_count = 2;
      } else if (chance < one_chance) {
        status_count = 1;
      }

      for (int i = 0; i < status_count; ++i) {
        StatusType st = static_cast<StatusType>(dist_type(gen_));
        field.GetCell(x, y).AddStatus(st);
      }
    }
  }
}