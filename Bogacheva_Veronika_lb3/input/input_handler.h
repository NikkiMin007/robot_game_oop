#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <string>
#include <unordered_map>

#include "game_command.h"

class InputHandler {
 private:
  const size_t kRequiredCommandsCount =
      15;  // сколько всего команд должно быть в файле

  std::unordered_map<sf::Keyboard::Key, GameCommand>
      key_to_command_;  // словарь клавиша -> команда
  std::string
      status_message_;  // сообщение о том как прошла загрузка controls.txt
  bool loaded_from_file_ = false;  // удалось ли загрузить раскладку из файла

  std::string ToUpper(
      const std::string& text) const;  // переводит строку в верхний регистр
  std::optional<GameCommand> ParseCommand(
      const std::string& name) const;  // парсит имя команды
  std::optional<sf::Keyboard::Key> ParseKey(
      const std::string& name) const;  // парсит название клавиши

 public:
  InputHandler();  // ставит управление по умолчанию

  void SetDefaultControls();  // сбрасывает раскладку на дефолтную
  bool LoadFromFile(
      const std::string& filepath);  // загружает и проверяет файл управления

  GameCommand GetCommand(
      sf::Keyboard::Key key) const;  // возвращает команду по нажатой клавише
  const std::string& GetStatusMessage() const;  // текст результата загрузки
  bool IsLoadedFromFile() const;                // загружено ли из файла
};

#endif  // INPUT_HANDLER_H