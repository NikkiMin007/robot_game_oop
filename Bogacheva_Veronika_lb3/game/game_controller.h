#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#define FPS_LIMIT 60
#define ATTACK_AROUND_DAMAGE 50
#define ATTACK_AROUND_COST 15
#define LONG_RANGE_DAMAGE 40
#define LONG_RANGE_COST 10
#define HEAL_AMOUNT 30
#define HEAL_COST 15
#define TELEPORT_COST 20
#define RANDOM_LEVELS_COUNT 3
#define SAVE_FILE_PATH "savegame.txt"

#include <SFML/Graphics.hpp>
#include <functional>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <variant>

#include "console_menu.h"
#include "console_messenger.h"
#include "endless_level_generator.h"
#include "fixed_level_generator.h"
#include "game.h"
#include "iability.h"
#include "input_handler.h"
#include "level_config.h"
#include "random_level_generator.h"
#include "save_manager.h"
#include "sfml_renderer.h"

class GameController {
 private:
  using GameVariant =
      std::variant<std::monostate, Game<FixedLevelGenerator>,
                   Game<RandomLevelGenerator<RANDOM_LEVELS_COUNT>>,
                   Game<EndlessLevelGenerator>>;  // хранит активный режим игры
  ConsoleMessenger messenger_;                    // вывод сообщений в консоль
  ConsoleMenu menu_;                              // меню и чтение ввода
  SaveManager save_manager_;    // сохранение и загрузка в файл
  LevelConfig base_config_;     // базовый конфиг уровня
  sf::RenderWindow window_;     // окно SFML
  SfmlRenderer renderer_;       // отрисовщик
  InputHandler input_handler_;  // привязка клавиш к командам
  std::unordered_map<GameCommand, std::function<void()>>
      command_handlers_;  // таблица обработчиков команд
  GameVariant game_;      // текущий объект игры
  bool is_running_;       // работает ли главное приложение
  bool game_over_;        // флаг конца игры
  int aim_ability_index_;  // индекс выбранной способности (-1 если не
                           // прицеливаемся)

  template <typename Func>
  void VisitGame(
      Func&& func) {  // удобный вызов метода у активной игры из variant
    std::visit(
        [&](auto& active_game) {
          using T = std::decay_t<decltype(active_game)>;
          if constexpr (!std::is_same_v<T, std::monostate>) {
            func(active_game);
          }
        },
        game_);
  }

  void InitCommandHandlers();  // заполняет словарь команд
  std::unique_ptr<IAbility> CreateAbility(
      AbilityType type, Field& field,
      std::vector<Robot>& enemies);  // фабрика способностей по типу
  void ShowMainMenu();               // показ главного меню и обработка выбора
  void StartNewGame();               // запуск новой игры в выбранном режиме
  void ReturnToMenu();               // выход из текущего забега обратно в меню
  void RunGameLoop();                // цикл окна SFML и событий
  void ChooseStartingAbility();      // выбор первой способности перед стартом
  void HandleLevelUpUI();            // обработка повышения ранга через меню
  void SelectAbilitySlot(int slot);  // выбор слота способности по кнопке
  void ProcessMoveCommand(char move);  // обработка шага или пропуска хода
  void HandleKeyPress(sf::Keyboard::Key key);  // обработка нажатий клавиш
  void HandleMouseClick(int mouse_x,
                        int mouse_y);   // обработка клика мыши для способностей
  GameModeType GetCurrentMode() const;  // определяет какой режим сейчас запущен
  void SaveCurrentGame();               // сохраняет текущее состояние
  bool LoadSavedGame(bool from_menu);   // загружает сохранение из файла

 public:
  explicit GameController(
      const LevelConfig& config);  // конструктор контроллера

  void
  Run();  // точка входа, настраивает кодировку, стиль, управление и крутит меню
};

#endif  // GAME_CONTROLLER_H