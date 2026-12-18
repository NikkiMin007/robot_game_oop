// heal.cpp
#include "heal.h"

#include <memory>

#include "robot.h"
#include "shield.h"

Heal::Heal(int heal_amount, int energy_cost)
    : heal_amount_(heal_amount), energy_cost_(energy_cost) {}

bool Heal::Apply(Robot& caster) {
  if (caster.GetEnergy() < energy_cost_) {
    return false;
  }

  int current_hp = caster.GetHealth();
  int max_hp = caster.GetMaxHealth();
  int overheal = (current_hp + heal_amount_) - max_hp;

  if (overheal > 0) {
    caster.AddStatus(std::make_unique<Shield>(overheal));
  }
  caster.SetHealth(current_hp + heal_amount_);
  caster.SetEnergy(caster.GetEnergy() - energy_cost_);

  return true;
}

int Heal::GetEnergyCost() const { return energy_cost_; }
void Heal::Upgrade() {
  heal_amount_ += HEAL_UPGRADE_BONUS;
  upgrade_level_++;
}
int Heal::GetUpgradeLevel() const { return upgrade_level_; }
std::string Heal::GetName() const { return "Лечение"; }
AbilityType Heal::GetType() const { return AbilityType::Heal; }