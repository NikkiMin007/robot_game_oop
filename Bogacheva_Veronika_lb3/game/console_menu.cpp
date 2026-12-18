#include "console_menu.h"

#include <iostream>

ConsoleMenu::ConsoleMenu(const ConsoleMessenger& messenger)
    : messenger_(messenger) {}

int ConsoleMenu::ReadChoice(int min_val, int max_val) const {
  int value = 0;
  bool valid_choice = false;

  while (!valid_choice && !std::cin.eof() && !std::cin.bad()) {
    messenger_.PrintPrompt();
    if (!(std::cin >> value)) {
      if (std::cin.eof() || std::cin.bad()) {
        break;
      }
      std::cin.clear();
      std::cin.ignore(10000, '\n');
      messenger_.PrintInfo("Некорректный ввод! Введите число от " +
                           std::to_string(min_val) + " до " +
                           std::to_string(max_val) + ".\n");
      continue;
    }

    if (value < min_val || value > max_val) {
      std::cin.ignore(10000, '\n');
      messenger_.PrintInfo("Некорректный ввод! Введите число от " +
                           std::to_string(min_val) + " до " +
                           std::to_string(max_val) + ".\n");
    } else {
      valid_choice = true;
    }
  }

  if (!valid_choice) {
    return min_val;
  }
  return value;
}

int ConsoleMenu::PromptVisualMode() const {
  messenger_.PrintInfo(
      "\nВыберите режим визуализации:\n"
      "  1 - Стандартная визуализация\n"
      "  2 - Настраиваемая визуализация из файла (visual_test.txt)\n");
  return ReadChoice(1, 2);
}

int ConsoleMenu::PromptMainMenu() const {
  messenger_.PrintInfo(
      "\n================ ГЛАВНОЕ МЕНЮ ================\n"
      "  1 - Новая игра\n"
      "  2 - Загрузить игру\n"
      "  3 - Выход\n");
  return ReadChoice(1, 3);
}

int ConsoleMenu::PromptGameMode(int random_levels_count) const {
  messenger_.PrintInfo(
      "\nВыберите режим игры:\n"
      "  1 - Фиксированные уровни\n"
      "  2 - Случайные уровни (" +
      std::to_string(random_levels_count) +
      " ур., сложность растёт)\n"
      "  3 - Бесконечный режим\n");
  return ReadChoice(1, 3);
}

AbilityType ConsoleMenu::PromptStartingAbility() const {
  messenger_.PrintInfo(
      "\nУправление настраивается в controls.txt (по умолчанию:\n"
      "WASD - ход, Space - конец хода, Tab - смена режимов визуализации, 1..4 + ЛКМ - "
      "способность,\n"
      "Esc - отмена прицела, F5/F9 - сохранение/загрузка, M - меню, Q - "
      "выход).\n\n"
      "Выберите стартовую способность робота:\n"
      "  1 - Удар вокруг\n"
      "  2 - Дальний удар\n"
      "  3 - Лечение\n"
      "  4 - Телепортация\n");
  int choice = ReadChoice(1, 4);
  return static_cast<AbilityType>(choice - 1);
}

int ConsoleMenu::PromptLevelUpAction(bool has_missing_abilities) const {
  messenger_.PrintInfo("\nРанг повышен! Выберите способ улучшения:\n");
  if (has_missing_abilities) {
    messenger_.PrintInfo(
        "  1 - Улучшить имеющуюся способность\n"
        "  2 - Получить новую способность\n");
    return ReadChoice(1, 2);
  }
  messenger_.PrintInfo(
      "Все 4 способности уже получены — доступно улучшение.\n");
  return 1;
}

int ConsoleMenu::PromptUpgradeAbilityIndex(
    const std::vector<std::string>& ability_names) const {
  messenger_.PrintInfo("Выберите способность для улучшения:\n");
  for (size_t i = 0; i < ability_names.size(); ++i) {
    messenger_.PrintInfo("  " + std::to_string(i + 1) + " - " +
                         ability_names[i] + "\n");
  }
  return ReadChoice(1, static_cast<int>(ability_names.size())) - 1;
}

AbilityType ConsoleMenu::PromptNewAbilityType(
    const std::vector<std::pair<AbilityType, std::string>>& missing_abilities)
    const {
  messenger_.PrintInfo("Выберите новую способность:\n");
  for (size_t i = 0; i < missing_abilities.size(); ++i) {
    messenger_.PrintInfo("  " + std::to_string(i + 1) + " - " +
                         missing_abilities[i].second + "\n");
  }
  int choice = ReadChoice(1, static_cast<int>(missing_abilities.size()));
  return missing_abilities[choice - 1].first;
}