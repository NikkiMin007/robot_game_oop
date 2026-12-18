#include "save_manager.h"

#include <set>

void SaveManager::WriteRobot(std::ofstream& out,
                             const GameSnapshot::RobotData& robot) const {
  const RobotStats& s = robot.stats;
  out << s.max_health << ' ' << s.max_energy << ' ' << s.attack_power << ' '
      << s.energy_cost << ' ' << s.exp_for_up << ' ' << s.bonus_hp << ' '
      << s.bonus_en << ' ' << s.bonus_attack << ' ' << s.exp_up << ' '
      << s.heal_mult << ' ' << s.radius_view << ' ' << s.speed << '\n';

  out << robot.health << ' ' << robot.energy << ' ' << robot.experience << ' '
      << robot.level << ' ' << robot.x << ' ' << robot.y << ' '
      << robot.current_ap << '\n';

  out << robot.abilities.size() << '\n';
  for (const auto& ab : robot.abilities) {
    out << static_cast<int>(ab.type) << ' ' << ab.upgrade_level << '\n';
  }

  out << robot.statuses.size() << '\n';
  for (const auto& st : robot.statuses) {
    out << static_cast<int>(st.type) << ' ' << st.value << '\n';
  }
}

bool SaveManager::Save(const std::string& filepath,
                       const GameSnapshot& snapshot) {
  std::ofstream out(filepath);
  if (!out.is_open()) {
    last_error_ = "Не удалось открыть файл '" + filepath + "' для записи.";
    return false;
  }

  out << kSaveHeader << '\n';
  out << static_cast<int>(snapshot.mode) << ' ' << snapshot.current_level << ' '
      << snapshot.current_turn_speed << ' ' << snapshot.field_width << ' '
      << snapshot.field_lenght << '\n';

  for (const auto& cell : snapshot.cells) {
    out << static_cast<int>(cell.type) << ' ' << (cell.explored ? 1 : 0) << ' '
        << cell.statuses.size();
    for (StatusType st : cell.statuses) {
      out << ' ' << static_cast<int>(st);
    }
    out << '\n';
  }

  out << snapshot.factories.size() << '\n';
  for (const auto& factory : snapshot.factories) {
    out << factory.x << ' ' << factory.y << ' ' << factory.spawn_time << ' '
        << factory.current_timer << '\n';
  }

  WriteRobot(out, snapshot.player);

  out << snapshot.enemies.size() << '\n';
  for (const auto& enemy : snapshot.enemies) {
    WriteRobot(out, enemy);
  }

  out << snapshot.friends.size() << '\n';
  for (const auto& friend_r : snapshot.friends) {
    WriteRobot(out, friend_r);
  }

  if (!out.good()) {
    last_error_ = "Ошибка записи данных в файл сохранения.";
    return false;
  }

  last_error_.clear();
  return true;
}

bool SaveManager::ReadAndValidateRobot(std::ifstream& in,
                                       GameSnapshot::RobotData& out_robot,
                                       int field_width, int field_lenght,
                                       const GameSnapshot& snapshot,
                                       bool is_player) {
  RobotStats& s = out_robot.stats;
  if (!(in >> s.max_health >> s.max_energy >> s.attack_power >> s.energy_cost >>
        s.exp_for_up >> s.bonus_hp >> s.bonus_en >> s.bonus_attack >>
        s.exp_up >> s.heal_mult >> s.radius_view >> s.speed)) {
    last_error_ = "Повреждены характеристики робота в сохранении.";
    return false;
  }

  if (s.max_health <= 0 || s.max_energy <= 0 || s.attack_power < 0 ||
      s.energy_cost < 0 || s.exp_for_up <= 0 || s.radius_view < 1 ||
      s.speed < 1) {
    last_error_ = "Недопустимые характеристики робота в сохранении.";
    return false;
  }

  if (!(in >> out_robot.health >> out_robot.energy >> out_robot.experience >>
        out_robot.level >> out_robot.x >> out_robot.y >>
        out_robot.current_ap)) {
    last_error_ = "Повреждено состояние робота в сохранении.";
    return false;
  }

  if (out_robot.health <= 0 || out_robot.health > s.max_health ||
      out_robot.energy < 0 || out_robot.energy > s.max_energy ||
      out_robot.experience < 0 || out_robot.level < 1 ||
      out_robot.current_ap < 0) {
    last_error_ = "Некорректные значения HP, энергии, опыта или ранга робота.";
    return false;
  }

  if (out_robot.x < 0 || out_robot.x >= field_width || out_robot.y < 0 ||
      out_robot.y >= field_lenght) {
    last_error_ = "Координаты робота выходят за границы поля.";
    return false;
  }

  const auto& cell = snapshot.cells[out_robot.y * field_width + out_robot.x];
  if (cell.type == Passability::Impassable ||
      cell.type == Passability::Factory) {
    last_error_ = "Робот находится на непроходимой клетке.";
    return false;
  }

  size_t ab_count = 0;
  if (!(in >> ab_count) || ab_count > 4) {
    last_error_ = "Некорректное количество способностей у робота.";
    return false;
  }

  std::set<int> seen_abilities;
  out_robot.abilities.clear();
  for (size_t i = 0; i < ab_count; ++i) {
    int type_val = -1;
    int upgrade_lvl = -1;
    if (!(in >> type_val >> upgrade_lvl) || type_val < 0 || type_val > 3 ||
        upgrade_lvl < 0 || upgrade_lvl > 100) {
      last_error_ = "Некорректные данные способности робота.";
      return false;
    }
    if (is_player && seen_abilities.count(type_val) > 0) {
      last_error_ = "Обнаружены дубликаты способностей игрока в сохранении.";
      return false;
    }
    seen_abilities.insert(type_val);
    out_robot.abilities.push_back(
        {static_cast<AbilityType>(type_val), upgrade_lvl});
  }

  size_t st_count = 0;
  if (!(in >> st_count) || st_count > 4) {
    last_error_ = "Некорректное количество статусов у робота.";
    return false;
  }

  out_robot.statuses.clear();
  for (size_t i = 0; i < st_count; ++i) {
    int type_val = -1;
    int val = 0;
    if (!(in >> type_val >> val) || type_val < 0 || type_val > 3 || val <= 0) {
      last_error_ = "Некорректные данные статуса робота.";
      return false;
    }
    out_robot.statuses.push_back({static_cast<StatusType>(type_val), val});
  }

  return true;
}

std::optional<GameSnapshot> SaveManager::Load(const std::string& filepath) {
  std::ifstream in(filepath);
  if (!in.is_open()) {
    last_error_ = "Файл сохранения '" + filepath + "' не найден.";
    return std::nullopt;
  }

  std::string header;
  if (!(in >> header) || header != kSaveHeader) {
    last_error_ = "Неверный или повреждённый заголовок файла сохранения.";
    return std::nullopt;
  }

  GameSnapshot snapshot;
  int mode_val = -1;
  if (!(in >> mode_val >> snapshot.current_level >>
        snapshot.current_turn_speed >> snapshot.field_width >>
        snapshot.field_lenght)) {
    last_error_ = "Повреждены основные параметры сохранения.";
    return std::nullopt;
  }

  if (mode_val < 0 || mode_val > 2 || snapshot.current_level < 0 ||
      snapshot.current_turn_speed < 0) {
    last_error_ = "Недопустимый режим игры или номер уровня в сохранении.";
    return std::nullopt;
  }

  if (snapshot.field_width < kMinFieldSize ||
      snapshot.field_width > kMaxFieldSize ||
      snapshot.field_lenght < kMinFieldSize ||
      snapshot.field_lenght > kMaxFieldSize) {
    last_error_ = "Недопустимые размеры игрового поля в сохранении.";
    return std::nullopt;
  }

  snapshot.mode = static_cast<GameModeType>(mode_val);

  const size_t total_cells =
      static_cast<size_t>(snapshot.field_width) * snapshot.field_lenght;
  snapshot.cells.resize(total_cells);

  for (size_t i = 0; i < total_cells; ++i) {
    int type_val = -1;
    int explored_val = -1;
    size_t st_count = 0;
    if (!(in >> type_val >> explored_val >> st_count) || type_val < 0 ||
        type_val > 3 || (explored_val != 0 && explored_val != 1) ||
        st_count > 10) {
      last_error_ = "Повреждены данные клеток игрового поля.";
      return std::nullopt;
    }

    snapshot.cells[i].type = static_cast<Passability>(type_val);
    snapshot.cells[i].explored = (explored_val == 1);
    for (size_t s = 0; s < st_count; ++s) {
      int st_type = -1;
      if (!(in >> st_type) || st_type < 0 || st_type > 3) {
        last_error_ = "Некорректный тип статуса на клетке поля.";
        return std::nullopt;
      }
      snapshot.cells[i].statuses.push_back(static_cast<StatusType>(st_type));
    }
  }

  size_t factory_count = 0;
  if (!(in >> factory_count) || factory_count > 50) {
    last_error_ = "Некорректное количество фабрик в сохранении.";
    return std::nullopt;
  }

  snapshot.factories.resize(factory_count);
  for (size_t i = 0; i < factory_count; ++i) {
    auto& f = snapshot.factories[i];
    if (!(in >> f.x >> f.y >> f.spawn_time >> f.current_timer) || f.x < 0 ||
        f.x + 1 >= snapshot.field_width || f.y < 0 ||
        f.y + 1 >= snapshot.field_lenght || f.spawn_time < 1 ||
        f.current_timer < 1 || f.current_timer > f.spawn_time) {
      last_error_ = "Некорректные параметры фабрики в сохранении.";
      return std::nullopt;
    }
  }

  if (!ReadAndValidateRobot(in, snapshot.player, snapshot.field_width,
                            snapshot.field_lenght, snapshot, true)) {
    return std::nullopt;
  }

  size_t enemy_count = 0;
  if (!(in >> enemy_count) || enemy_count > 200) {
    last_error_ = "Некорректное количество врагов в сохранении.";
    return std::nullopt;
  }
  snapshot.enemies.resize(enemy_count);
  for (size_t i = 0; i < enemy_count; ++i) {
    if (!ReadAndValidateRobot(in, snapshot.enemies[i], snapshot.field_width,
                              snapshot.field_lenght, snapshot, false)) {
      return std::nullopt;
    }
  }

  size_t friend_count = 0;
  if (!(in >> friend_count) || friend_count > 200) {
    last_error_ = "Некорректное количество союзников в сохранении.";
    return std::nullopt;
  }
  snapshot.friends.resize(friend_count);
  for (size_t i = 0; i < friend_count; ++i) {
    if (!ReadAndValidateRobot(in, snapshot.friends[i], snapshot.field_width,
                              snapshot.field_lenght, snapshot, false)) {
      return std::nullopt;
    }
  }

  std::string extra;
  if (in >> extra) {
    last_error_ = "Обнаружены лишние данные в конце файла сохранения.";
    return std::nullopt;
  }

  last_error_.clear();
  return snapshot;
}

const std::string& SaveManager::GetLastError() const { return last_error_; }