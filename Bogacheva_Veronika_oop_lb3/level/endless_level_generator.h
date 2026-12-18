// level/endless_level_generator.h
#ifndef ENDLESS_LEVEL_GENERATOR_H
#define ENDLESS_LEVEL_GENERATOR_H

#define STATUS_BONUS_PER_LEVEL 0.08
#define MAX_STATUS_BONUS 0.50

#include <optional>

#include "level_config.h"

class EndlessLevelGenerator {
 private:
  LevelConfig base_config_;  // базовые настройки, от которых растет сложность

 public:
  bool IsEndless() const {
    return true;
  }  // флаг бесконечного режима для шаблона Game

  explicit EndlessLevelGenerator(
      const LevelConfig& base_config);  // конструктор

  int GetLevelsCount() const;  // возвращает -1, так как уровни не кончаются
  std::optional<LevelConfig> GetLevel(
      int level_index) const;  // генерит конфиг для нужного номера уровня
};

#endif  // ENDLESS_LEVEL_GENERATOR_H