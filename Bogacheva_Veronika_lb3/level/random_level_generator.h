#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include <optional>

#include "endless_level_generator.h"
#include "level_config.h"

template <int LevelsCount>
class RandomLevelGenerator {
 private:
  EndlessLevelGenerator generator_;  // внутри юзаем бесконечный генератор

 public:
  bool IsEndless() const { return false; }  // конечное число уровней

  explicit RandomLevelGenerator(const LevelConfig& base_config)
      : generator_(base_config) {}  // конструктор

  int GetLevelsCount() const {
    return LevelsCount;
  }  // сколько всего уровней в забеге

  std::optional<LevelConfig> GetLevel(
      int level_index) const {  // возвращает уровень, если индекс в пределах
    if (level_index < 0 || level_index >= LevelsCount) {
      return std::nullopt;
    }
    return generator_.GetLevel(level_index);
  }
};

#endif  // RANDOM_LEVEL_GENERATOR_H