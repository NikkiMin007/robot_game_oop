#ifndef CONSOLE_MENU_H
#define CONSOLE_MENU_H

#include <string>
#include <utility>
#include <vector>

#include "console_messenger.h"
#include "iability.h"

class ConsoleMenu {
 private:
  const ConsoleMessenger& messenger_;  // ссылка на класс вывода сообщений

 public:
  explicit ConsoleMenu(const ConsoleMessenger& messenger);  // конструктор

  int ReadChoice(int min_val, int max_val)
      const;  // безопасное чтение числа из консоли в диапазоне
  int PromptVisualMode() const;  // выбор стиля визуализации при запуске
  int PromptMainMenu() const;    // главное меню игры
  int PromptGameMode(int random_levels_count)
      const;  // выбор режима уровней (фикс, рандом, бесконечный)
  AbilityType PromptStartingAbility()
      const;  // выбор стартовой способности и вывод управления
  int PromptLevelUpAction(bool has_missing_abilities)
      const;  // выбор при повышении ранга: улучшить или взять новую
  int PromptUpgradeAbilityIndex(const std::vector<std::string>& ability_names)
      const;  // выбор какую способность прокачать
  AbilityType PromptNewAbilityType(
      const std::vector<std::pair<AbilityType, std::string>>& missing_abilities)
      const;  // выбор новой способности из тех, которых еще нет
};

#endif  // CONSOLE_MENU_H