// long_range_shot.cpp
#include "long_range_shot.h"

#include <cmath>
#include <memory>

#include "burn.h"
#include "robot.h"

LongRangeShot::LongRangeShot(std::vector<Robot>& enemies, int damage,
                             int energy_cost)
    : enemies_(enemies), damage_(damage), energy_cost_(energy_cost) {}

bool LongRangeShot::Apply(Robot& caster) {
  if (caster.GetEnergy() < energy_cost_) {
    return false;
  }

  int target_x = caster.GetAimX();
  int target_y = caster.GetAimY();
  int dx = std::abs(target_x - caster.GetX());
  int dy = std::abs(target_y - caster.GetY());

  if (dx > LONG_RANGE_MAX_DIST || dy > LONG_RANGE_MAX_DIST) {
    return false;
  }

  for (Robot& enemy : enemies_) {
    if (enemy.GetHealth() > 0 && enemy.GetX() == target_x &&
        enemy.GetY() == target_y) {
      enemy.ApplyDamage(damage_);
      enemy.AddStatus(std::make_unique<Burn>(LONG_RANGE_BURN_TURNS));
      caster.SetEnergy(caster.GetEnergy() - energy_cost_);
      return true;
    }
  }

  return false;
}

int LongRangeShot::GetEnergyCost() const { return energy_cost_; }
void LongRangeShot::Upgrade() {
  damage_ += LONG_RANGE_UPGRADE_DAMAGE;
  upgrade_level_++;
}
int LongRangeShot::GetUpgradeLevel() const { return upgrade_level_; }
std::string LongRangeShot::GetName() const { return "Дальний удар"; }
AbilityType LongRangeShot::GetType() const {
  return AbilityType::LongRangeShot;
}