// teleport.cpp
#include "teleport.h"

#include <cmath>

#include "robot.h"

Teleport::Teleport(Field& field, int energy_cost)
    : field_(field), energy_cost_(energy_cost) {}

bool Teleport::Apply(Robot& caster) {
  if (caster.GetEnergy() < energy_cost_) {
    return false;
  }

  int target_x = caster.GetAimX();
  int target_y = caster.GetAimY();
  int dx = std::abs(target_x - caster.GetX());
  int dy = std::abs(target_y - caster.GetY());

  if (dx > TELEPORT_MAX_DIST || dy > TELEPORT_MAX_DIST ||
      !field_.IsValidateCoordinate(target_x, target_y) ||
      !field_.GetCell(target_x, target_y).IsPassable()) {
    return false;
  }

  caster.SetX(target_x);
  caster.SetY(target_y);
  caster.SetEnergy(caster.GetEnergy() - energy_cost_);

  return true;
}

int Teleport::GetEnergyCost() const { return energy_cost_; }

void Teleport::Upgrade() {
  if (energy_cost_ > TELEPORT_MIN_ENERGY_COST) {
    energy_cost_ -= TELEPORT_UPGRADE_COST_STEP;
    upgrade_level_++;
  }
}
int Teleport::GetUpgradeLevel() const { return upgrade_level_; }

std::string Teleport::GetName() const { return "Телепортация"; }
AbilityType Teleport::GetType() const { return AbilityType::Teleport; }