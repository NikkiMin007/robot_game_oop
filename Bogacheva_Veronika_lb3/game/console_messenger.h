#ifndef CONSOLE_MESSENGER_H
#define CONSOLE_MESSENGER_H

#include <string>

class ConsoleMessenger {
 public:
  ConsoleMessenger() = default;  // дефолтный конструктор

  void PrintInfo(
      const std::string& message) const;  // обычный вывод текста в консоль
  void PrintSystem(const std::string& message)
      const;  // системное сообщение с тегом [СИСТЕМА]
  void PrintError(const std::string& context,
                  const std::string& message)
      const;                 // вывод ошибки с указанием контекста в скобках
  void PrintPrompt() const;  // печатает приглашение для ввода "> "
};

#endif  // CONSOLE_MESSENGER_H