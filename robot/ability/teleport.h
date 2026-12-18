// teleport.h
#ifndef TELEPORT_H
#define TELEPORT_H

#define TELEPORT_MAX_DIST 5
#define TELEPORT_MIN_ENERGY_COST 5
#define TELEPORT_UPGRADE_COST_STEP 5

#include "field.h"
#include "iability.h"

class Teleport : public IAbility {
 private:
  Field& field_;           // ссылка на поле для проверки проходимости
  int energy_cost_;        // цена энергии
  int upgrade_level_ = 0;  // уровень прокачки

 public:
  Teleport(Field& field, int energy_cost);

  bool Apply(Robot& caster) override;    // переносит робота на целевую клетку
  int GetEnergyCost() const override;    // цена энергии
  void Upgrade() override;               // снижает цену энергии (до минимума)
  std::string GetName() const override;  // название
  AbilityType GetType() const override;  // тип способности
  int GetUpgradeLevel() const override;  // уровень улучшения
};

#endif  // TELEPORT_H