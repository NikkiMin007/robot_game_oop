#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H

#include <optional>
#include <string>
#include <vector>

#include "level_config.h"

class FixedLevelGenerator {
 private:
  std::vector<LevelConfig> levels_;  // список уровней, считанных из файла

 public:
  bool IsEndless() const { return false; }  // конечный режим

  FixedLevelGenerator(
      const std::string& filepath,
      const LevelConfig& base_config);  // читает уровни из levels.txt

  int GetLevelsCount() const;  // сколько всего уровней в списке
  std::optional<LevelConfig> GetLevel(
      int level_index) const;  // возвращает уровень по индексу
};

#endif  // FIXED_LEVEL_GENERATOR_H