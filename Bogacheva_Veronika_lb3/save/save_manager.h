#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <fstream>
#include <optional>
#include <string>

#include "game_snapshot.h"

class SaveManager {
 private:
  const char* kSaveHeader =
      "ROBOT_GAME_SAVE_V1";      // заголовок файла для проверки
  const int kMinFieldSize = 10;  // минимальный допустимый размер поля
  const int kMaxFieldSize = 50;  // максимальный допустимый размер поля

  std::string last_error_;  // текст последней ошибки

  void WriteRobot(std::ofstream& out,
                  const GameSnapshot::RobotData& robot)
      const;  // пишет данные одного робота в файл
  bool ReadAndValidateRobot(
      std::ifstream& in, GameSnapshot::RobotData& out_robot, int field_width,
      int field_lenght, const GameSnapshot& snapshot,
      bool is_player);  // читает робота и проверяет что данные не битые

 public:
  SaveManager() = default;

  bool Save(const std::string& filepath,
            const GameSnapshot& snapshot);  // сохраняет снимок в файл
  std::optional<GameSnapshot> Load(
      const std::string& filepath);         // загружает и валидирует сохранение
  const std::string& GetLastError() const;  // возвращает описание ошибки
};

#endif  // SAVE_MANAGER_H