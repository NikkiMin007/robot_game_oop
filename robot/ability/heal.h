// heal.h
#ifndef HEAL_H
#define HEAL_H

#define HEAL_UPGRADE_BONUS 20

#include "iability.h"

class Heal : public IAbility {
 private:
  int heal_amount_;        // сколько хп восстанавливает
  int energy_cost_;        // сколько энергии стоит
  int upgrade_level_ = 0;  // уровень прокачки

 public:
  Heal(int heal_amount, int energy_cost);

  bool Apply(Robot& caster) override;  // лечит робота, избыток переходит в щит
  int GetEnergyCost() const override;  // цена в энергии
  void Upgrade() override;             // увеличивает лечение
  std::string GetName() const override;  // название
  AbilityType GetType() const override;  // тип способности
  int GetUpgradeLevel() const override;  // уровень прокачки
};

#endif  // HEAL_H