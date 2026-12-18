#include "input_handler.h"

#include <cctype>
#include <fstream>
#include <set>
#include <sstream>

InputHandler::InputHandler() { SetDefaultControls(); }

std::string InputHandler::ToUpper(const std::string& text) const {
  std::string result = text;
  for (char& ch : result) {
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  }
  return result;
}

std::optional<GameCommand> InputHandler::ParseCommand(
    const std::string& name) const {
  const std::unordered_map<std::string, GameCommand> kCommands = {
      {"move_up", GameCommand::MoveUp},
      {"move_down", GameCommand::MoveDown},
      {"move_left", GameCommand::MoveLeft},
      {"move_right", GameCommand::MoveRight},
      {"end_turn", GameCommand::EndTurn},
      {"switch_display", GameCommand::SwitchDisplay},
      {"cancel_aim", GameCommand::CancelAim},
      {"ability_1", GameCommand::Ability1},
      {"ability_2", GameCommand::Ability2},
      {"ability_3", GameCommand::Ability3},
      {"ability_4", GameCommand::Ability4},
      {"save_game", GameCommand::SaveGame},
      {"load_game", GameCommand::LoadGame},
      {"main_menu", GameCommand::MainMenu},
      {"quit", GameCommand::Quit}};

  auto it = kCommands.find(name);
  if (it != kCommands.end()) {
    return it->second;
  }
  return std::nullopt;
}

std::optional<sf::Keyboard::Key> InputHandler::ParseKey(
    const std::string& name) const {
  std::string upper = ToUpper(name);

  if (upper.size() == 1) {
    char ch = upper[0];
    if (ch >= 'A' && ch <= 'Z') {
      return static_cast<sf::Keyboard::Key>(sf::Keyboard::A + (ch - 'A'));
    }
    if (ch >= '0' && ch <= '9') {
      return static_cast<sf::Keyboard::Key>(sf::Keyboard::Num0 + (ch - '0'));
    }
  }

  const std::unordered_map<std::string, sf::Keyboard::Key> kSpecialKeys = {
      {"UP", sf::Keyboard::Up},         {"DOWN", sf::Keyboard::Down},
      {"LEFT", sf::Keyboard::Left},     {"RIGHT", sf::Keyboard::Right},
      {"SPACE", sf::Keyboard::Space},   {"TAB", sf::Keyboard::Tab},
      {"ESCAPE", sf::Keyboard::Escape}, {"ENTER", sf::Keyboard::Enter},
      {"F5", sf::Keyboard::F5},         {"F9", sf::Keyboard::F9}};

  auto it = kSpecialKeys.find(upper);
  if (it != kSpecialKeys.end()) {
    return it->second;
  }
  return std::nullopt;
}

void InputHandler::SetDefaultControls() {
  key_to_command_ = {{sf::Keyboard::W, GameCommand::MoveUp},
                     {sf::Keyboard::S, GameCommand::MoveDown},
                     {sf::Keyboard::A, GameCommand::MoveLeft},
                     {sf::Keyboard::D, GameCommand::MoveRight},
                     {sf::Keyboard::Space, GameCommand::EndTurn},
                     {sf::Keyboard::Tab, GameCommand::SwitchDisplay},
                     {sf::Keyboard::Escape, GameCommand::CancelAim},
                     {sf::Keyboard::Num1, GameCommand::Ability1},
                     {sf::Keyboard::Num2, GameCommand::Ability2},
                     {sf::Keyboard::Num3, GameCommand::Ability3},
                     {sf::Keyboard::Num4, GameCommand::Ability4},
                     {sf::Keyboard::F5, GameCommand::SaveGame},
                     {sf::Keyboard::F9, GameCommand::LoadGame},
                     {sf::Keyboard::M, GameCommand::MainMenu},
                     {sf::Keyboard::Q, GameCommand::Quit}};
}

bool InputHandler::LoadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    status_message_ = "Файл управления '" + filepath +
                      "' не найден. Установлено управление по умолчанию.";
    loaded_from_file_ = false;
    SetDefaultControls();
    return false;
  }

  std::unordered_map<sf::Keyboard::Key, GameCommand> temp_bindings;
  std::set<GameCommand> seen_commands;

  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line.empty() || line[0] == '#') {
      continue;
    }

    std::istringstream iss(line);
    std::string cmd_str;
    std::string key_str;
    std::string extra;

    if (!(iss >> cmd_str >> key_str) || (iss >> extra)) {
      status_message_ =
          "Ошибка формата в файле управления. Установлено управление по "
          "умолчанию.";
      loaded_from_file_ = false;
      SetDefaultControls();
      return false;
    }

    auto cmd = ParseCommand(cmd_str);
    if (!cmd) {
      status_message_ = "Неизвестная команда '" + cmd_str +
                        "' в файле управления. Установлено управление по "
                        "умолчанию.";
      loaded_from_file_ = false;
      SetDefaultControls();
      return false;
    }

    auto key = ParseKey(key_str);
    if (!key) {
      status_message_ = "Неизвестная клавиша '" + key_str +
                        "' в файле управления. Установлено управление по "
                        "умолчанию.";
      loaded_from_file_ = false;
      SetDefaultControls();
      return false;
    }

    if (seen_commands.count(cmd.value()) > 0) {
      status_message_ = "На команду '" + cmd_str +
                        "' назначено несколько клавиш. Установлено управление "
                        "по умолчанию.";
      loaded_from_file_ = false;
      SetDefaultControls();
      return false;
    }

    if (temp_bindings.count(key.value()) > 0) {
      status_message_ = "Клавиша '" + key_str +
                        "' назначена на несколько команд. Установлено "
                        "управление по умолчанию.";
      loaded_from_file_ = false;
      SetDefaultControls();
      return false;
    }

    seen_commands.insert(cmd.value());
    temp_bindings[key.value()] = cmd.value();
  }

  if (seen_commands.size() != kRequiredCommandsCount) {
    status_message_ =
        "Не на все команды назначена клавиша в файле управления. Установлено "
        "управление по умолчанию.";
    loaded_from_file_ = false;
    SetDefaultControls();
    return false;
  }

  key_to_command_ = std::move(temp_bindings);
  status_message_ = "Управление успешно загружено из файла '" + filepath + "'.";
  loaded_from_file_ = true;
  return true;
}

GameCommand InputHandler::GetCommand(sf::Keyboard::Key key) const {
  auto it = key_to_command_.find(key);
  if (it != key_to_command_.end()) {
    return it->second;
  }
  return GameCommand::Unknown;
}

const std::string& InputHandler::GetStatusMessage() const {
  return status_message_;
}

bool InputHandler::IsLoadedFromFile() const { return loaded_from_file_; }