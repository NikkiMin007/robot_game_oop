// attack_around.h
#ifndef ATTACK_AROUND_H
#define ATTACK_AROUND_H

#define ATTACK_AROUND_BASE_RADIUS 1

#include <vector>

#include "iability.h"

class AtackAroundAbility : public IAbility {
 private:
  std::vector<Robot>& enemies_;  // ссылка на список врагов
  int damage_;                   // урон по площади
  int energy_cost_;              // цена в энергии
  int radius_;                   // радиус удара
  int upgrade_level_ = 0;        // уровень прокачки

 public:
  AtackAroundAbility(std::vector<Robot>& enemies, int damage, int energy_cost);

  bool Apply(
      Robot& caster) override;  // бьет всех врагов вокруг и вешает перегрузку
  int GetEnergyCost() const override;    // цена энергии
  void Upgrade() override;               // увеличивает радиус на 1
  AbilityType GetType() const override;  // тип способности
  std::string GetName() const override;  // название
  int GetUpgradeLevel() const override;  // уровень улучшения
};

#endif  // ATTACK_AROUND_H