// long_range_shot.h
#ifndef LONG_RANGE_SHOT_H
#define LONG_RANGE_SHOT_H

#define LONG_RANGE_MAX_DIST 3
#define LONG_RANGE_BURN_TURNS 3
#define LONG_RANGE_UPGRADE_DAMAGE 15

#include <vector>

#include "iability.h"

class LongRangeShot : public IAbility {
 private:
  std::vector<Robot>& enemies_;  // ссылка на врагов
  int damage_;                   // урон выстрела
  int energy_cost_;              // цена энергии
  int upgrade_level_ = 0;        // уровень улучшения

 public:
  LongRangeShot(std::vector<Robot>& enemies, int damage, int energy_cost);

  bool Apply(
      Robot& caster) override;  // стреляет в выбранную клетку и поджигает врага
  int GetEnergyCost() const override;    // цена энергии
  void Upgrade() override;               // увеличивает урон
  AbilityType GetType() const override;  // тип способности
  std::string GetName() const override;  // название
  int GetUpgradeLevel() const override;  // уровень улучшения
};

#endif  // LONG_RANGE_SHOT_H