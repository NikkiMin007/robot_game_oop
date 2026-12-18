// attack_around.cpp
#include "attack_around.h"

#include <cmath>
#include <memory>

#include "overload.h"
#include "robot.h"

AtackAroundAbility::AtackAroundAbility(std::vector<Robot>& enemies, int damage,
                                       int energy_cost)
    : enemies_(enemies),
      damage_(damage),
      energy_cost_(energy_cost),
      radius_(ATTACK_AROUND_BASE_RADIUS) {}

bool AtackAroundAbility::Apply(Robot& caster) {
  if (caster.GetEnergy() < energy_cost_) {
    return false;
  }

  for (Robot& enemy : enemies_) {
    if (enemy.GetHealth() <= 0) {
      continue;
    }
    int dx = std::abs(enemy.GetX() - caster.GetX());
    int dy = std::abs(enemy.GetY() - caster.GetY());
    if (dx <= radius_ && dy <= radius_) {
      enemy.ApplyDamage(damage_);
      enemy.AddStatus(std::make_unique<Overload>());
    }
  }

  caster.SetEnergy(caster.GetEnergy() - energy_cost_);
  return true;
}

int AtackAroundAbility::GetEnergyCost() const { return energy_cost_; }
void AtackAroundAbility::Upgrade() {
  radius_++;
  upgrade_level_++;
}
int AtackAroundAbility::GetUpgradeLevel() const { return upgrade_level_; }
std::string AtackAroundAbility::GetName() const { return "Удар вокруг"; }
AbilityType AtackAroundAbility::GetType() const {
  return AbilityType::AttackAround;
}