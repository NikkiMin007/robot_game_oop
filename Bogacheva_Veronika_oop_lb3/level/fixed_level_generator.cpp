#include "fixed_level_generator.h"

#include <fstream>
#include <sstream>

FixedLevelGenerator::FixedLevelGenerator(const std::string& filepath,
                                         const LevelConfig& base_config) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    levels_.push_back(base_config);
    return;
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') {
      continue;
    }

    std::istringstream iss(line);
    LevelConfig cfg = base_config;
    if (iss >> cfg.field_width >> cfg.field_lenght >> cfg.impassable_cell >>
        cfg.hard_cell >> cfg.count_enemies >> cfg.count_factories >>
        cfg.spawn_rate_factory >> cfg.count_friend >> cfg.enemy_start_rank >>
        cfg.status_chance_bonus) {
      levels_.push_back(cfg);
    }
  }

  if (levels_.empty()) {
    levels_.push_back(base_config);
  }
}

int FixedLevelGenerator::GetLevelsCount() const {
  return static_cast<int>(levels_.size());
}

std::optional<LevelConfig> FixedLevelGenerator::GetLevel(
    int level_index) const {
  if (level_index < 0 || level_index >= static_cast<int>(levels_.size())) {
    return std::nullopt;
  }
  return levels_[level_index];
}