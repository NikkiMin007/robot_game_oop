#include "robot.h"

#include "iability.h"

Robot::Robot(const RobotStats& init_stats, RobotType init_type_robot) {
  stats_ = init_stats;
  if (stats_.speed < MIN_ROBOT_SPEED) {
    stats_.speed = MIN_ROBOT_SPEED;
  }
  current_ap_ = stats_.speed;
  type_robot_ = init_type_robot;

  health_ = stats_.max_health;
  energy_ = stats_.max_energy;

  experience_current_ = 0;

  x_ = 0;
  y_ = 0;
}

void Robot::SetHealth(int val) {
  if (val < 0) {
    this->health_ = 0;
  } else if (val > stats_.max_health) {
    this->health_ = stats_.max_health;
  } else {
    this->health_ = val;
  }
}

int Robot::GetHealth() const { return health_; }

void Robot::SetEnergy(int val) {
  if (val < 0)
    this->energy_ = 0;
  else if (val < stats_.max_energy)
    this->energy_ = val;
  else
    this->energy_ = stats_.max_energy;
}

int Robot::GetEnergy() const { return energy_; }

RobotType Robot::GetTypeRobot() const { return type_robot_; }

void Robot::SetX(int new_X) { x_ = new_X; }

int Robot::GetX() const { return x_; }

void Robot::SetY(int new_Y) { y_ = new_Y; }

int Robot::GetY() const { return y_; }

int Robot::GetAttack() const { return stats_.attack_power; }

void Robot::Interaction(Robot& target) {
  bool is_ally = ((this->type_robot_ == RobotType::Player ||
                   this->type_robot_ == RobotType::Friend) &&
                  (target.GetTypeRobot() == RobotType::Player ||
                   target.GetTypeRobot() == RobotType::Friend)) ||
                 (this->type_robot_ == RobotType::Enemy &&
                  target.GetTypeRobot() == RobotType::Enemy);

  if (is_ally) {
    target.SetHealth(target.GetHealth() + this->GetAttack());
    this->SetHealth(this->GetHealth() + target.GetAttack());
  } else {
    if (this->GetEnergy() >= this->stats_.energy_cost) {
      target.ApplyDamage(this->GetAttack());
      this->SetEnergy(this->GetEnergy() - this->stats_.energy_cost);
    } else {
      target.ApplyDamage(this->GetAttack() / LOW_ENERGY_DAMAGE_DIVIDER);
    }
  }
}
bool Robot::AddExperience(int gained_experience) {
  bool is_runk_up = false;
  if (gained_experience >= 0) experience_current_ += gained_experience;
  if (experience_current_ >= stats_.exp_for_up) {
    RankUp();
    is_runk_up = true;
  }
  return is_runk_up;
}

void Robot::RankUp() {
  level_++;
  experience_current_ -= stats_.exp_for_up;
  stats_.exp_for_up = static_cast<int>(stats_.exp_for_up * stats_.exp_up);

  stats_.max_health += stats_.bonus_hp;
  stats_.max_energy += stats_.bonus_en;
  stats_.attack_power += stats_.bonus_attack;

  SetEnergy(stats_.max_energy);
  SetHealth(stats_.max_health);
}

int Robot::GetRadiusView() const { return stats_.radius_view; }

int Robot::GetSpeed() const { return stats_.speed; }

void Robot::SetSpeed(int new_speed) { stats_.speed = new_speed; }

int Robot::GetCurrentAP() const { return current_ap_; }

void Robot::SetCurrentAP(int val) { current_ap_ = val; }

void Robot::SetAimTarget(int x, int y) {
  aim_x_ = x;
  aim_y_ = y;
}

int Robot::GetAimX() const { return aim_x_; }
int Robot::GetAimY() const { return aim_y_; }

void Robot::AddAbility(std::unique_ptr<IAbility> ability) {
  if (ability != nullptr) {
    abilities_.push_back(std::move(ability));
  }
}

IAbility* Robot::GetAbility(int index) const {
  if (index >= 0 && index < abilities_.size()) {
    return abilities_[index].get();
  }
  return nullptr;
}

int Robot::GetAbilitiesCount() const {
  return static_cast<int>(abilities_.size());
}

int Robot::FindStatusIndex(StatusType type) const {
  for (int i = static_cast<int>(statuses_.size()) - 1; i >= 0; --i) {
    if (statuses_[i]->GetType() == type) {
      return i;
    }
  }
  return -1;
}

void Robot::ApplyDamage(int damage) {
  int shield_idx = FindStatusIndex(StatusType::Shield);
  if (shield_idx != -1) {
    int shield_val = statuses_[shield_idx]->GetValue();
    statuses_[shield_idx]->Affect(damage);
    if (statuses_[shield_idx]->IsExpired()) {
      statuses_.erase(statuses_.begin() + shield_idx);
    }
    damage -= shield_val;
  }

  if (damage > 0) {
    SetHealth(GetHealth() - damage);
  }
}

void Robot::AddStatus(std::unique_ptr<IStatus> status) {
  if (!status) {
    return;
  }
  int idx = FindStatusIndex(status->GetType());
  if (idx != -1) {
    statuses_[idx]->Extend(status->GetValue());
    return;
  }
  statuses_.push_back(std::move(status));
}

void Robot::ProcessStatuses() {
  int burn_idx = FindStatusIndex(StatusType::Burn);
  if (burn_idx != -1) {
    ApplyDamage(BURN_DAMAGE_PER_TICK);
    burn_idx = FindStatusIndex(StatusType::Burn);
    if (burn_idx != -1) {
      statuses_[burn_idx]->Affect(1);
    }
  }

  int slow_idx = FindStatusIndex(StatusType::Slow);
  if (slow_idx != -1) {
    statuses_[slow_idx]->Affect(1);
  }

  for (int i = static_cast<int>(statuses_.size()) - 1; i >= 0; --i) {
    if (statuses_[i]->IsExpired()) {
      statuses_.erase(statuses_.begin() + i);
    }
  }
}

bool Robot::CanMove() const { return FindStatusIndex(StatusType::Slow) == -1; }

bool Robot::TryUseAbility() {
  int overload_idx = FindStatusIndex(StatusType::Overload);
  if (overload_idx != -1) {
    statuses_[overload_idx]->Affect(1);
    if (statuses_[overload_idx]->IsExpired()) {
      statuses_.erase(statuses_.begin() + overload_idx);
    }
    return false;
  }
  return true;
}

int Robot::GetMaxHealth() const { return stats_.max_health; }
std::string Robot::GetStatuses() const {
  if (statuses_.empty()) {
    return "None";
  }

  std::string res = "";
  for (const auto& s : statuses_) {
    if (s->IsExpired()) continue;
    switch (s->GetType()) {
      case StatusType::Slow:
        res += "Slow ";
        break;
      case StatusType::Burn:
        res += "Burn ";
        break;
      case StatusType::Overload:
        res += "Overload ";
        break;
      case StatusType::Shield:
        res += "Shield ";
        break;
    }
  }
  return res;
}

int Robot::GetLevel() const { return level_; }

void Robot::ApplyStartingRank(int target_level) {
  while (level_ < target_level) {
    level_++;
    stats_.max_health += stats_.bonus_hp;
    stats_.max_energy += stats_.bonus_en;
    stats_.attack_power += stats_.bonus_attack;
  }
  SetHealth(stats_.max_health);
  SetEnergy(stats_.max_energy);
}

void Robot::PrepareForNextLevel() {
  SetEnergy(stats_.max_energy);
  statuses_.clear();
  current_ap_ = stats_.speed;
}

bool Robot::HasAbility(AbilityType type) const {
  for (const auto& ability : abilities_) {
    if (ability && ability->GetType() == type) {
      return true;
    }
  }
  return false;
}

const RobotStats& Robot::GetStats() const { return stats_; }

int Robot::GetExperience() const { return experience_current_; }

const std::vector<std::unique_ptr<IStatus>>& Robot::GetActiveStatuses() const {
  return statuses_;
}

void Robot::RestoreState(const RobotStats& stats, int health, int energy,
                         int exp, int level, int x, int y, int current_ap) {
  stats_ = stats;
  if (stats_.speed < MIN_ROBOT_SPEED) {
    stats_.speed = MIN_ROBOT_SPEED;
  }
  level_ = level < 1 ? 1 : level;
  experience_current_ = exp < 0 ? 0 : exp;
  x_ = x;
  y_ = y;
  current_ap_ = current_ap < 0 ? 0 : current_ap;
  SetHealth(health);
  SetEnergy(energy);
  abilities_.clear();
  statuses_.clear();
}