#include "game_controller.h"

#include <Windows.h>

#include <string>
#include <utility>
#include <vector>

#include "attack_around.h"
#include "heal.h"
#include "long_range_shot.h"
#include "teleport.h"

GameController::GameController(const LevelConfig& config)
    : messenger_(),
      menu_(messenger_),
      base_config_(config),
      renderer_(window_, true, &messenger_),
      game_(std::monostate{}),
      is_running_(true),
      game_over_(false),
      aim_ability_index_(-1) {
  InitCommandHandlers();
}

void GameController::InitCommandHandlers() {
  command_handlers_ = {
      {GameCommand::Quit,
       [this]() {
         is_running_ = false;
         window_.close();
       }},
      {GameCommand::MainMenu, [this]() { ReturnToMenu(); }},
      {GameCommand::SwitchDisplay, [this]() { renderer_.NextDisplayMode(); }},
      {GameCommand::CancelAim,
       [this]() {
         if (!game_over_ && aim_ability_index_ != -1) {
           aim_ability_index_ = -1;
           messenger_.PrintSystem("Прицеливание отменено.");
         }
       }},
      {GameCommand::MoveUp, [this]() { ProcessMoveCommand('w'); }},
      {GameCommand::MoveDown, [this]() { ProcessMoveCommand('s'); }},
      {GameCommand::MoveLeft, [this]() { ProcessMoveCommand('a'); }},
      {GameCommand::MoveRight, [this]() { ProcessMoveCommand('d'); }},
      {GameCommand::EndTurn, [this]() { ProcessMoveCommand('r'); }},
      {GameCommand::Ability1, [this]() { SelectAbilitySlot(0); }},
      {GameCommand::Ability2, [this]() { SelectAbilitySlot(1); }},
      {GameCommand::Ability3, [this]() { SelectAbilitySlot(2); }},
      {GameCommand::Ability4, [this]() { SelectAbilitySlot(3); }},
      {GameCommand::SaveGame, [this]() { SaveCurrentGame(); }},
      {GameCommand::LoadGame, [this]() { LoadSavedGame(false); }}};
}

std::unique_ptr<IAbility> GameController::CreateAbility(
    AbilityType type, Field& field, std::vector<Robot>& enemies) {
  switch (type) {
    case AbilityType::AttackAround:
      return std::make_unique<AtackAroundAbility>(enemies, ATTACK_AROUND_DAMAGE,
                                                  ATTACK_AROUND_COST);
    case AbilityType::LongRangeShot:
      return std::make_unique<LongRangeShot>(enemies, LONG_RANGE_DAMAGE,
                                             LONG_RANGE_COST);
    case AbilityType::Heal:
      return std::make_unique<Heal>(HEAL_AMOUNT, HEAL_COST);
    case AbilityType::Teleport:
      return std::make_unique<Teleport>(field, TELEPORT_COST);
  }
  return std::make_unique<Heal>(HEAL_AMOUNT, HEAL_COST);
}

void GameController::ShowMainMenu() {
  int choice = menu_.PromptMainMenu();
  if (choice == 1) {
    StartNewGame();
  } else if (choice == 2) {
    LoadSavedGame(true);
  } else {
    is_running_ = false;
  }
}

void GameController::StartNewGame() {
  int mode = menu_.PromptGameMode(RANDOM_LEVELS_COUNT);
  game_over_ = false;
  aim_ability_index_ = -1;

  if (mode == 1) {
    game_.emplace<Game<FixedLevelGenerator>>(
        FixedLevelGenerator("levels.txt", base_config_), &renderer_);
  } else if (mode == 2) {
    game_.emplace<Game<RandomLevelGenerator<RANDOM_LEVELS_COUNT>>>(
        RandomLevelGenerator<RANDOM_LEVELS_COUNT>(base_config_), &renderer_);
  } else {
    game_.emplace<Game<EndlessLevelGenerator>>(
        EndlessLevelGenerator(base_config_), &renderer_);
  }

  ChooseStartingAbility();
  RunGameLoop();
}

void GameController::ReturnToMenu() {
  messenger_.PrintSystem("Выход в главное меню.");
  game_.emplace<std::monostate>();
  aim_ability_index_ = -1;
  game_over_ = false;
  window_.close();
}

GameModeType GameController::GetCurrentMode() const {
  if (std::holds_alternative<Game<FixedLevelGenerator>>(game_)) {
    return GameModeType::Fixed;
  }
  if (std::holds_alternative<Game<RandomLevelGenerator<RANDOM_LEVELS_COUNT>>>(
          game_)) {
    return GameModeType::Random;
  }
  return GameModeType::Endless;
}

void GameController::SaveCurrentGame() {
  if (game_over_ || std::holds_alternative<std::monostate>(game_)) {
    messenger_.PrintSystem("Сейчас невозможно сохранить игру.");
    return;
  }

  GameModeType mode = GetCurrentMode();
  GameSnapshot snapshot;
  VisitGame(
      [&](auto& active_game) { snapshot = active_game.CreateSnapshot(mode); });

  if (save_manager_.Save(SAVE_FILE_PATH, snapshot)) {
    messenger_.PrintSystem("Игра успешно сохранена в файл '" +
                           std::string(SAVE_FILE_PATH) + "'.");
  } else {
    messenger_.PrintError("ОШИБКА СОХРАНЕНИЯ", save_manager_.GetLastError());
  }
}

bool GameController::LoadSavedGame(bool from_menu) {
  auto snapshot_opt = save_manager_.Load(SAVE_FILE_PATH);
  if (!snapshot_opt) {
    messenger_.PrintError("ОШИБКА ЗАГРУЗКИ", save_manager_.GetLastError());
    return false;
  }

  const GameSnapshot& snapshot = snapshot_opt.value();

  if (snapshot.mode == GameModeType::Fixed) {
    FixedLevelGenerator gen("levels.txt", base_config_);
    if (!gen.GetLevel(snapshot.current_level)) {
      messenger_.PrintError("ОШИБКА ЗАГРУЗКИ",
                            "Уровень " +
                                std::to_string(snapshot.current_level + 1) +
                                " отсутствует в levels.txt.");
      return false;
    }
    game_.emplace<Game<FixedLevelGenerator>>(std::move(gen), &renderer_);
  } else if (snapshot.mode == GameModeType::Random) {
    RandomLevelGenerator<RANDOM_LEVELS_COUNT> gen(base_config_);
    if (!gen.GetLevel(snapshot.current_level)) {
      messenger_.PrintError("ОШИБКА ЗАГРУЗКИ",
                            "Уровень " +
                                std::to_string(snapshot.current_level + 1) +
                                " выходит за пределы случайного режима.");
      return false;
    }
    game_.emplace<Game<RandomLevelGenerator<RANDOM_LEVELS_COUNT>>>(
        std::move(gen), &renderer_);
  } else {
    EndlessLevelGenerator gen(base_config_);
    if (!gen.GetLevel(snapshot.current_level)) {
      messenger_.PrintError("ОШИБКА ЗАГРУЗКИ", "Некорректный номер уровня.");
      return false;
    }
    game_.emplace<Game<EndlessLevelGenerator>>(std::move(gen), &renderer_);
  }

  aim_ability_index_ = -1;
  VisitGame([&](auto& active_game) {
    active_game.RestoreFromSnapshot(snapshot);
    game_over_ = active_game.IsGameOver();
  });

  messenger_.PrintSystem("Игра успешно загружена из файла '" +
                         std::string(SAVE_FILE_PATH) + "' (уровень " +
                         std::to_string(snapshot.current_level + 1) + ").");

  if (from_menu) {
    RunGameLoop();
  }
  return true;
}

void GameController::ChooseStartingAbility() {
  AbilityType selected = menu_.PromptStartingAbility();
  VisitGame([&](auto& game) {
    game.GivePlayerAbility(
        CreateAbility(selected, game.GetField(), game.GetEnemies()));
  });
  messenger_.PrintInfo("Способность выбрана. Начинаем игру!\n\n");
}

void GameController::HandleLevelUpUI() {
  std::vector<std::pair<AbilityType, std::string>> all_abilities = {
      {AbilityType::AttackAround, "Удар вокруг"},
      {AbilityType::LongRangeShot, "Дальний удар"},
      {AbilityType::Heal, "Лечение"},
      {AbilityType::Teleport, "Телепортация"}};

  std::vector<std::pair<AbilityType, std::string>> missing_abilities;
  VisitGame([&](auto& game) {
    for (const auto& item : all_abilities) {
      if (!game.HasPlayerAbility(item.first)) {
        missing_abilities.push_back(item);
      }
    }
  });

  int action = menu_.PromptLevelUpAction(!missing_abilities.empty());

  if (action == 1) {
    std::vector<std::string> ability_names;
    VisitGame([&](auto& game) {
      int count = game.GetPlayerAbilitiesCount();
      ability_names.reserve(static_cast<size_t>(count));
      for (int i = 0; i < count; ++i) {
        ability_names.push_back(game.GetPlayerAbilityName(i));
      }
    });

    if (!ability_names.empty()) {
      int index = menu_.PromptUpgradeAbilityIndex(ability_names);
      VisitGame([&](auto& game) { game.UpgradeAbility(index); });
      messenger_.PrintInfo("Способность улучшена! Возвращайтесь в окно.\n");
    }
  } else {
    AbilityType chosen_type = menu_.PromptNewAbilityType(missing_abilities);
    VisitGame([&](auto& game) {
      game.GivePlayerAbility(
          CreateAbility(chosen_type, game.GetField(), game.GetEnemies()));
    });
    messenger_.PrintInfo(
        "Новая способность добавлена! Возвращайтесь в окно.\n");
  }
}

void GameController::SelectAbilitySlot(int slot) {
  if (game_over_) {
    return;
  }
  VisitGame([&](auto& game) {
    if (slot < game.GetPlayerAbilitiesCount()) {
      aim_ability_index_ = slot;
      messenger_.PrintInfo("Выбрана способность «" +
                           game.GetPlayerAbilityName(slot) +
                           "». Кликните ЛКМ по полю (Esc - отмена).\n");
    } else {
      messenger_.PrintInfo("В этом слоте нет способности.\n");
    }
  });
}

void GameController::ProcessMoveCommand(char move) {
  if (game_over_ || aim_ability_index_ != -1) {
    return;
  }

  bool level_up = false;
  VisitGame([&](auto& game) {
    if (move != 'r' && game.GetPlayerEnergy() < game.GetMoveEnergyCost()) {
      messenger_.PrintInfo(
          "Недостаточно энергии! Завершите ход, чтобы подзарядиться.\n");
      return;
    }

    int prev_level = game.GetCurrentLevel();
    game_over_ = game.Update(move);

    if (game.GetCurrentLevel() > prev_level && !game.IsGameOver()) {
      int total = game.GetTotalLevels();
      if (total > 0) {
        messenger_.PrintSystem("Уровень пройден! Переход на уровень " +
                               std::to_string(game.GetCurrentLevel()) + " из " +
                               std::to_string(total) + ".");
      } else {
        messenger_.PrintSystem("Уровень пройден! Переход на уровень " +
                               std::to_string(game.GetCurrentLevel()) + ".");
      }
    }

    if (game.IsGameOver()) {
      game_over_ = true;
      messenger_.PrintSystem(
          "Игра окончена. Выйдите в меню или закройте игру.");
    } else if (game.CheckForAbility()) {
      level_up = true;
    }
  });

  if (level_up) {
    HandleLevelUpUI();
  }
}

void GameController::HandleKeyPress(sf::Keyboard::Key key) {
  GameCommand cmd = input_handler_.GetCommand(key);
  auto it = command_handlers_.find(cmd);
  if (it != command_handlers_.end()) {
    it->second();
  }
}

void GameController::HandleMouseClick(int mouse_x, int mouse_y) {
  if (game_over_ || aim_ability_index_ == -1) {
    return;
  }
  if (mouse_y < static_cast<int>(UI_OFFSET)) {
    return;
  }

  int target_x = mouse_x / static_cast<int>(CELL_SIZE);
  int target_y =
      (mouse_y - static_cast<int>(UI_OFFSET)) / static_cast<int>(CELL_SIZE);

  bool level_up = false;
  VisitGame([&](auto& game) {
    int prev_level = game.GetCurrentLevel();
    if (game.UseAbility(aim_ability_index_, target_x, target_y)) {
      messenger_.PrintInfo("Способность успешно применена!\n");
      aim_ability_index_ = -1;

      if (game.GetCurrentLevel() > prev_level && !game.IsGameOver()) {
        int total = game.GetTotalLevels();
        if (total > 0) {
          messenger_.PrintSystem("Уровень пройден! Переход на уровень " +
                                 std::to_string(game.GetCurrentLevel()) +
                                 " из " + std::to_string(total) + ".");
        } else {
          messenger_.PrintSystem("Уровень пройден! Переход на уровень " +
                                 std::to_string(game.GetCurrentLevel()) + ".");
        }
      }

      if (game.IsGameOver()) {
        game_over_ = true;
        messenger_.PrintSystem(
            "Игра окончена. Выйдите в меню или закройте игру.");
      } else if (game.CheckForAbility()) {
        level_up = true;
      }
    } else {
      messenger_.PrintInfo(
          "Не удалось применить способность (мало энергии, перегрузка, "
          "неверная цель или радиус).\n");
      aim_ability_index_ = -1;
    }
  });

  if (level_up) {
    HandleLevelUpUI();
  }
}

void GameController::RunGameLoop() {
  window_.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
                 "Robot Game");
  window_.setFramerateLimit(FPS_LIMIT);
  VisitGame([](auto& game) { game.UpdateFOV(); });

  while (window_.isOpen()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        ReturnToMenu();
      } else if (event.type == sf::Event::KeyPressed) {
        HandleKeyPress(event.key.code);
      } else if (event.type == sf::Event::MouseButtonPressed &&
                 event.mouseButton.button == sf::Mouse::Left) {
        HandleMouseClick(event.mouseButton.x, event.mouseButton.y);
      }
    }

    if (window_.isOpen()) {
      VisitGame([](auto& game) { game.RenderCurrentState(); });
      window_.display();
    }
  }
}

void GameController::Run() {
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  int visual_choice = menu_.PromptVisualMode();
  renderer_.SetUseFileStyle(visual_choice == 2);

  input_handler_.LoadFromFile("controls.txt");
  messenger_.PrintSystem(input_handler_.GetStatusMessage());

  while (is_running_) {
    if (std::holds_alternative<std::monostate>(game_)) {
      ShowMainMenu();
    }
  }
}