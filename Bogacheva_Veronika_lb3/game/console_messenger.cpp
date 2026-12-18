#include "console_messenger.h"

#include <iostream>

void ConsoleMessenger::PrintInfo(const std::string& message) const {
  std::cout << message;
}

void ConsoleMessenger::PrintSystem(const std::string& message) const {
  std::cout << message << "\n";
}

void ConsoleMessenger::PrintError(const std::string& context,
                                  const std::string& message) const {
  std::cout << "[" << context << "]: " << message << "\n";
}

void ConsoleMessenger::PrintPrompt() const { std::cout << "> "; }