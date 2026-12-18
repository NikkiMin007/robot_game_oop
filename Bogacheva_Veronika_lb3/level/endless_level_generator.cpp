#include "endless_level_generator.h"

EndlessLevelGenerator::EndlessLevelGenerator(const LevelConfig& base_config)
    : base_config_(base_config) {}

int EndlessLevelGenerator::GetLevelsCount() const { return -1; }

std::optional<LevelConfig> EndlessLevelGenerator::GetLevel(
    int level_index) const {
  if (level_index < 0) {
    return std::nullopt;
  }

  LevelConfig cfg = base_config_;
  cfg.count_enemies = base_config_.count_enemies + level_index * 2;
  cfg.enemy_start_rank = 1 + level_index;

  double bonus = level_index * STATUS_BONUS_PER_LEVEL;
  if (bonus > MAX_STATUS_BONUS) {
    bonus = MAX_STATUS_BONUS;
  }
  cfg.status_chance_bonus = bonus;

  return cfg;
}