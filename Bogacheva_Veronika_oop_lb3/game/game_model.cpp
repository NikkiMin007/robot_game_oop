#include "game_model.h"

#include <cmath>
#include <utility>

#include "attack_around.h"
#include "burn.h"
#include "heal.h"
#include "level_generator.h"
#include "long_range_shot.h"
#include "overload.h"
#include "shield.h"
#include "slow.h"
#include "teleport.h"

GameModel::GameModel(const LevelConfig& config, IRenderer* init_renderer)
    : current_config_(config),
      game_field_(config.field_width, config.field_lenght),
      player_(config.player_stats, RobotType::Player),
      renderer_(init_renderer),
      gen_(std::random_device{}()) {
  current_turn_speed_ = player_.GetSpeed();
  player_.SetCurrentAP(current_turn_speed_);

  LevelGenerator generator;
  generator.Generate(current_config_, game_field_, player_, enemies_, friends_,
                     factories_);
}

Robot* GameModel::GetRobot(int target_x, int target_y) {
  if (player_.GetX() == target_x && player_.GetY() == target_y) {
    return &player_;
  }
  for (auto& friend_r : friends_) {
    if (friend_r.GetX() == target_x && friend_r.GetY() == target_y) {
      return &friend_r;
    }
  }
  for (auto& enemy : enemies_) {
    if (enemy.GetX() == target_x && enemy.GetY() == target_y) {
      return &enemy;
    }
  }
  return nullptr;
}

bool GameModel::MoveRobot(Robot& actor, int dx, int dy) {
  if (dx == 0 && dy == 0) {
    return false;
  }
  if (!actor.CanMove()) {
    return false;
  }
  if (actor.GetEnergy() < current_config_.sub_en) {
    return false;
  }

  int val_x = actor.GetX() + dx;
  int val_y = actor.GetY() + dy;

  if (!game_field_.IsValidateCoordinate(val_x, val_y)) {
    return false;
  }
  if (!game_field_.GetCell(val_x, val_y).IsPassable()) {
    return false;
  }

  int step_cost = current_config_.cost_normal;
  if (game_field_.GetCell(val_x, val_y).GetType() == Passability::Hard) {
    step_cost = current_config_.cost_hard;
  }
  if (actor.GetSpeed() < step_cost) {
    return false;
  }

  Robot* occupied = GetRobot(val_x, val_y);
  if (occupied != nullptr) {
    actor.Interaction(*occupied);
    return true;
  }

  actor.SetX(val_x);
  actor.SetY(val_y);
  actor.SetEnergy(actor.GetEnergy() - current_config_.sub_en);
  return true;
}

void GameModel::UpdateFOV() {
  int px = player_.GetX();
  int py = player_.GetY();
  int r = player_.GetRadiusView();

  for (int dy = -r; dy <= r; ++dy) {
    for (int dx = -r; dx <= r; ++dx) {
      int check_x = px + dx;
      int check_y = py + dy;
      if (game_field_.IsValidateCoordinate(check_x, check_y) &&
          (dx * dx + dy * dy) <= (r * r)) {
        game_field_.GetCell(check_x, check_y).SetExplored(true);
      }
    }
  }
}

void GameModel::RemoveDeadEnemies() {
  for (int i = static_cast<int>(enemies_.size()) - 1; i >= 0; --i) {
    if (enemies_[i].GetHealth() <= 0) {
      if (player_.AddExperience(current_config_.bonus_exp)) {
        level_up_for_ability_ = true;
      }
      enemies_.erase(enemies_.begin() + i);
    }
  }
}

void GameModel::ApplyCellStatus(Robot& actor) {
  Cell& cell = game_field_.GetCell(actor.GetX(), actor.GetY());
  if (cell.GetStatus().empty()) {
    return;
  }

  StatusType st = cell.RemoveStatus();
  switch (st) {
    case StatusType::Slow:
      actor.AddStatus(std::make_unique<Slow>(CELL_SLOW_TURNS));
      break;
    case StatusType::Burn:
      actor.AddStatus(std::make_unique<Burn>(CELL_BURN_TURNS));
      break;
    case StatusType::Shield:
      actor.AddStatus(std::make_unique<Shield>(CELL_SHIELD_AMOUNT));
      break;
    case StatusType::Overload:
      actor.AddStatus(std::make_unique<Overload>());
      break;
  }
}

void GameModel::ProcessFriendsTurn() {
  std::uniform_int_distribution<int> dist(-1, 1);
  for (auto& friend_r : friends_) {
    MoveRobot(friend_r, dist(gen_), dist(gen_));
  }
}

bool GameModel::TryUseEnemyAbility(Robot& enemy) {
  if (enemy.GetAbilitiesCount() == 0) {
    return false;
  }

  IAbility* ab = enemy.GetAbility(0);
  if (!ab || enemy.GetEnergy() < ab->GetEnergyCost()) {
    return false;
  }

  if (ab->GetType() == AbilityType::Heal) {
    if (enemy.GetHealth() >
        enemy.GetMaxHealth() / ENEMY_HEAL_THRESHOLD_DIVIDER) {
      return false;
    }
    if (!enemy.TryUseAbility()) {
      return false;
    }
    return ab->Apply(enemy);
  }

  if (ab->GetType() == AbilityType::Teleport) {
    int dist_x = std::abs(player_.GetX() - enemy.GetX());
    int dist_y = std::abs(player_.GetY() - enemy.GetY());
    if (dist_x < ENEMY_TELEPORT_MIN_DIST && dist_y < ENEMY_TELEPORT_MIN_DIST) {
      return false;
    }

    for (int dy = -1; dy <= 1; ++dy) {
      for (int dx = -1; dx <= 1; ++dx) {
        int tx = player_.GetX() + dx;
        int ty = player_.GetY() + dy;
        int tp_dx = std::abs(tx - enemy.GetX());
        int tp_dy = std::abs(ty - enemy.GetY());

        if (game_field_.IsValidateCoordinate(tx, ty) &&
            game_field_.GetCell(tx, ty).IsPassable() &&
            GetRobot(tx, ty) == nullptr && tp_dx <= TELEPORT_MAX_DIST &&
            tp_dy <= TELEPORT_MAX_DIST) {
          if (!enemy.TryUseAbility()) {
            return false;
          }
          enemy.SetAimTarget(tx, ty);
          return ab->Apply(enemy);
        }
      }
    }
  }

  return false;
}

void GameModel::ProcessEnemiesTurn() {
  for (auto& enemy : enemies_) {
    if (TryUseEnemyAbility(enemy)) {
      continue;
    }

    int ex = 0;
    int ey = 0;
    if (player_.GetX() > enemy.GetX())
      ex = 1;
    else if (player_.GetX() < enemy.GetX())
      ex = -1;
    else if (player_.GetY() > enemy.GetY())
      ey = 1;
    else if (player_.GetY() < enemy.GetY())
      ey = -1;

    MoveRobot(enemy, ex, ey);
  }
}

void GameModel::ProcessEndOfTurn() {
  player_.SetEnergy(player_.GetEnergy() + ENERGY_REGEN);
  player_.ProcessStatuses();
  ApplyCellStatus(player_);

  for (auto& friend_r : friends_) {
    friend_r.SetEnergy(friend_r.GetEnergy() + ENERGY_REGEN);
    friend_r.ProcessStatuses();
    ApplyCellStatus(friend_r);
  }

  for (auto& enemy : enemies_) {
    enemy.SetEnergy(enemy.GetEnergy() + ENERGY_REGEN);
    enemy.ProcessStatuses();
    ApplyCellStatus(enemy);
  }
}

void GameModel::ProcessFactories() {
  const int p_dx[FACTORY_SIZE] = {-1, 0, 1, 2, 2, 2, 2, 1, 0, -1, -1, -1};
  const int p_dy[FACTORY_SIZE] = {-1, -1, -1, -1, 0, 1, 2, 2, 2, 2, 1, 0};
  std::uniform_int_distribution<int> ab_dist(0, 1);

  for (auto& factory : factories_) {
    if (!factory.Tick()) {
      continue;
    }

    for (int i = 0; i < FACTORY_SIZE; ++i) {
      int check_x = factory.Get_X() + p_dx[i];
      int check_y = factory.Get_Y() + p_dy[i];

      if (game_field_.IsValidateCoordinate(check_x, check_y) &&
          game_field_.GetCell(check_x, check_y).IsPassable() &&
          GetRobot(check_x, check_y) == nullptr) {
        Robot new_enemy(current_config_.enemy_stats, RobotType::Enemy);
        new_enemy.SetX(check_x);
        new_enemy.SetY(check_y);

        if (ab_dist(gen_) == 0) {
          new_enemy.AddAbility(
              std::make_unique<Heal>(ENEMY_HEAL_AMOUNT, ENEMY_HEAL_COST));
        } else {
          new_enemy.AddAbility(
              std::make_unique<Teleport>(game_field_, ENEMY_TELEPORT_COST));
        }

        enemies_.push_back(std::move(new_enemy));
        break;
      }
    }
  }
}

bool GameModel::Update(char move) {
  if (IsGameOver()) {
    return true;
  }

  int dx = 0;
  int dy = 0;

  switch (move) {
    case 'w':
    case 'W':
      dy = -1;
      break;
    case 'a':
    case 'A':
      dx = -1;
      break;
    case 'd':
    case 'D':
      dx = 1;
      break;
    case 's':
    case 'S':
      dy = 1;
      break;
    case 'r':
    case 'R':
      break;
    case 'q':
    case 'Q':
      return true;
    default:
      return false;
  }

  if (!player_.CanMove() || move == 'r' || move == 'R') {
    current_turn_speed_ = 0;
    player_.SetCurrentAP(0);
  } else {
    if (!MoveRobot(player_, dx, dy)) {
      return false;
    }

    int step_cost = current_config_.cost_normal;
    if (game_field_.GetCell(player_.GetX(), player_.GetY()).GetType() ==
        Passability::Hard) {
      step_cost = current_config_.cost_hard;
    }
    current_turn_speed_ -= step_cost;
    player_.SetCurrentAP(current_turn_speed_);
  }

  RemoveDeadEnemies();
  if (enemies_.empty()) {
    UpdateFOV();
    return true;
  }

  UpdateFOV();

  if (current_turn_speed_ > 0) {
    return false;
  }

  ProcessFriendsTurn();
  ProcessEnemiesTurn();
  RemoveDeadEnemies();

  if (IsGameOver()) {
    UpdateFOV();
    return true;
  }

  ProcessEndOfTurn();
  RemoveDeadEnemies();

  if (IsGameOver()) {
    UpdateFOV();
    return true;
  }

  ProcessFactories();

  current_turn_speed_ = player_.GetSpeed();
  player_.SetCurrentAP(current_turn_speed_);
  UpdateFOV();
  return false;
}

void GameModel::RenderCurrentState() {
  renderer_->Draw(game_field_, player_, enemies_, friends_);
}

void GameModel::GivePlayerAbility(std::unique_ptr<IAbility> ability) {
  player_.AddAbility(std::move(ability));
}

bool GameModel::UseAbility(int index, int target_x, int target_y) {
  IAbility* ability = player_.GetAbility(index);
  if (!ability || player_.GetEnergy() < ability->GetEnergyCost()) {
    return false;
  }

  if (ability->GetType() == AbilityType::Teleport &&
      GetRobot(target_x, target_y) != nullptr) {
    return false;
  }

  if (!player_.TryUseAbility()) {
    return false;
  }

  player_.SetAimTarget(target_x, target_y);
  bool success = ability->Apply(player_);

  if (success) {
    RemoveDeadEnemies();
    UpdateFOV();
  }
  return success;
}

bool GameModel::CheckForAbility() {
  if (level_up_for_ability_) {
    level_up_for_ability_ = false;
    return true;
  }
  return false;
}

void GameModel::UpgradeAbility(int index) {
  IAbility* ab = player_.GetAbility(index);
  if (ab) {
    ab->Upgrade();
  }
}

int GameModel::GetPlayerAbilitiesCount() const {
  return player_.GetAbilitiesCount();
}

std::string GameModel::GetPlayerAbilityName(int index) const {
  if (auto ab = player_.GetAbility(index)) {
    return ab->GetName();
  }
  return "Unknown";
}

bool GameModel::IsGameOver() const {
  return player_.GetHealth() <= 0 || enemies_.empty();
}

void GameModel::LoadNextLevel(const LevelConfig& config) {
  current_config_ = config;
  game_field_.Reset(config.field_width, config.field_lenght);
  enemies_.clear();
  friends_.clear();
  factories_.clear();

  player_.PrepareForNextLevel();
  current_turn_speed_ = player_.GetSpeed();

  LevelGenerator generator;
  generator.Generate(current_config_, game_field_, player_, enemies_, friends_,
                     factories_);
  UpdateFOV();
}

bool GameModel::IsPlayerDead() const { return player_.GetHealth() <= 0; }

bool GameModel::IsLevelCleared() const {
  return enemies_.empty() && player_.GetHealth() > 0;
}

bool GameModel::HasPlayerAbility(AbilityType type) const {
  return player_.HasAbility(type);
}

GameSnapshot::RobotData GameModel::PackRobot(const Robot& robot) const {
  GameSnapshot::RobotData data;
  data.stats = robot.GetStats();
  data.health = robot.GetHealth();
  data.energy = robot.GetEnergy();
  data.experience = robot.GetExperience();
  data.level = robot.GetLevel();
  data.x = robot.GetX();
  data.y = robot.GetY();
  data.current_ap = robot.GetCurrentAP();

  int ab_count = robot.GetAbilitiesCount();
  for (int i = 0; i < ab_count; ++i) {
    if (IAbility* ab = robot.GetAbility(i)) {
      data.abilities.push_back({ab->GetType(), ab->GetUpgradeLevel()});
    }
  }

  for (const auto& st : robot.GetActiveStatuses()) {
    if (st && !st->IsExpired()) {
      data.statuses.push_back({st->GetType(), st->GetValue()});
    }
  }
  return data;
}

std::unique_ptr<IAbility> GameModel::CreateAbility(AbilityType type,
                                                   RobotType owner_type,
                                                   int upgrade_level) {
  std::unique_ptr<IAbility> ability;
  if (owner_type == RobotType::Enemy) {
    if (type == AbilityType::Heal) {
      ability = std::make_unique<Heal>(ENEMY_HEAL_AMOUNT, ENEMY_HEAL_COST);
    } else {
      ability = std::make_unique<Teleport>(game_field_, ENEMY_TELEPORT_COST);
    }
  } else {
    switch (type) {
      case AbilityType::AttackAround:
        ability = std::make_unique<AtackAroundAbility>(enemies_, 50, 15);
        break;
      case AbilityType::LongRangeShot:
        ability = std::make_unique<LongRangeShot>(enemies_, 40, 10);
        break;
      case AbilityType::Heal:
        ability = std::make_unique<Heal>(30, 15);
        break;
      case AbilityType::Teleport:
        ability = std::make_unique<Teleport>(game_field_, 20);
        break;
    }
  }

  for (int i = 0; i < upgrade_level && ability; ++i) {
    ability->Upgrade();
  }
  return ability;
}

std::unique_ptr<IStatus> GameModel::CreateStatus(StatusType type,
                                                 int value) const {
  switch (type) {
    case StatusType::Slow:
      return std::make_unique<Slow>(value);
    case StatusType::Overload:
      return std::make_unique<Overload>(value);
    case StatusType::Burn:
      return std::make_unique<Burn>(value);
    case StatusType::Shield:
      return std::make_unique<Shield>(value);
  }
  return std::make_unique<Slow>(value);
}

void GameModel::UnpackRobot(const GameSnapshot::RobotData& data,
                            Robot& target) {
  target.RestoreState(data.stats, data.health, data.energy, data.experience,
                      data.level, data.x, data.y, data.current_ap);
  for (const auto& ab : data.abilities) {
    target.AddAbility(
        CreateAbility(ab.type, target.GetTypeRobot(), ab.upgrade_level));
  }
  for (const auto& st : data.statuses) {
    target.AddStatus(CreateStatus(st.type, st.value));
  }
}

GameSnapshot GameModel::CreateSnapshot(GameModeType mode,
                                       int current_level) const {
  GameSnapshot snapshot;
  snapshot.mode = mode;
  snapshot.current_level = current_level;
  snapshot.current_turn_speed = current_turn_speed_;
  snapshot.field_width = game_field_.GetWidth();
  snapshot.field_lenght = game_field_.GetLenght();

  snapshot.cells.reserve(static_cast<size_t>(snapshot.field_width) *
                         snapshot.field_lenght);
  for (int y = 0; y < snapshot.field_lenght; ++y) {
    for (int x = 0; x < snapshot.field_width; ++x) {
      const Cell& cell = game_field_.GetCell(x, y);
      snapshot.cells.push_back(
          {cell.GetType(), cell.IsExplored(), cell.GetStatus()});
    }
  }

  for (const auto& factory : factories_) {
    snapshot.factories.push_back({factory.Get_X(), factory.Get_Y(),
                                  factory.GetSpawnTime(),
                                  factory.GetCurrentTime()});
  }

  snapshot.player = PackRobot(player_);
  for (const auto& enemy : enemies_) {
    snapshot.enemies.push_back(PackRobot(enemy));
  }
  for (const auto& friend_r : friends_) {
    snapshot.friends.push_back(PackRobot(friend_r));
  }
  return snapshot;
}

void GameModel::RestoreFromSnapshot(const GameSnapshot& snapshot,
                                    const LevelConfig& level_config) {
  current_config_ = level_config;
  current_turn_speed_ = snapshot.current_turn_speed;
  level_up_for_ability_ = false;

  game_field_.Reset(snapshot.field_width, snapshot.field_lenght);
  for (int y = 0; y < snapshot.field_lenght; ++y) {
    for (int x = 0; x < snapshot.field_width; ++x) {
      const auto& c = snapshot.cells[y * snapshot.field_width + x];
      Cell& cell = game_field_.GetCell(x, y);
      cell.SetType(c.type);
      cell.SetExplored(c.explored);
      for (StatusType st : c.statuses) {
        cell.AddStatus(st);
      }
    }
  }

  factories_.clear();
  for (const auto& f : snapshot.factories) {
    FactoryRobot factory(f.x, f.y, f.spawn_time);
    factory.SetCurrentTime(f.current_timer);
    factories_.push_back(factory);
  }

  enemies_.clear();
  enemies_.reserve(snapshot.enemies.size());
  for (const auto& enemy_data : snapshot.enemies) {
    Robot enemy(enemy_data.stats, RobotType::Enemy);
    UnpackRobot(enemy_data, enemy);
    enemies_.push_back(std::move(enemy));
  }

  friends_.clear();
  friends_.reserve(snapshot.friends.size());
  for (const auto& friend_data : snapshot.friends) {
    Robot friend_r(friend_data.stats, RobotType::Friend);
    UnpackRobot(friend_data, friend_r);
    friends_.push_back(std::move(friend_r));
  }

  UnpackRobot(snapshot.player, player_);
  UpdateFOV();
}