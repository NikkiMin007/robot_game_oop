#include "visual_style_config.h"

#include <fstream>
#include <sstream>

void VisualStyleConfig::ResetToDefault() {
  ui_text_color_ = sf::Color::White;
  status_text_color_ = sf::Color::White;
  normal_cell_color_ = sf::Color(50, 120, 50);
  hard_cell_color_ = sf::Color(139, 69, 19);
  wall_cell_color_ = sf::Color(100, 100, 100);
  factory_cell_color_ = sf::Color(148, 0, 211);
}

bool VisualStyleConfig::ParseColor(const std::string& name,
                                   sf::Color& out_color) const {
  if (name == "White") {
    out_color = sf::Color::White;
    return true;
  }
  if (name == "Black") {
    out_color = sf::Color::Black;
    return true;
  }
  if (name == "Red") {
    out_color = sf::Color::Red;
    return true;
  }
  if (name == "Green") {
    out_color = sf::Color(50, 120, 50);
    return true;
  }
  if (name == "Blue") {
    out_color = sf::Color::Blue;
    return true;
  }
  if (name == "Yellow") {
    out_color = sf::Color::Yellow;
    return true;
  }
  if (name == "Cyan") {
    out_color = sf::Color::Cyan;
    return true;
  }
  if (name == "Magenta") {
    out_color = sf::Color::Magenta;
    return true;
  }
  if (name == "Gray") {
    out_color = sf::Color(100, 100, 100);
    return true;
  }
  if (name == "Brown") {
    out_color = sf::Color(139, 69, 19);
    return true;
  }
  if (name == "Purple") {
    out_color = sf::Color(148, 0, 211);
    return true;
  }
  return false;
}

std::string VisualStyleConfig::LoadFromFile(const std::string& filepath) {
  ResetToDefault();

  std::ifstream file(filepath);
  if (!file.is_open()) {
    return "Файл '" + filepath +
           "' не найден, используются цвета по умолчанию.";
  }

  std::ostringstream log;
  std::string line;
  int line_number = 0;
  while (std::getline(file, line)) {
    line_number++;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line.empty() || line[0] == '#') {
      continue;
    }

    std::istringstream iss(line);
    std::string key;
    std::string color_name;
    std::string extra;
    sf::Color parsed;

    if (!(iss >> key >> color_name) || (iss >> extra) ||
        !ParseColor(color_name, parsed)) {
      log << "Ошибка в строке " << line_number << " файла '" << filepath
          << "', используется цвет по умолчанию.\n";
      continue;
    }

    if (key == "ui_text") {
      ui_text_color_ = parsed;
    } else if (key == "status_text") {
      status_text_color_ = parsed;
    } else if (key == "normal_cell") {
      normal_cell_color_ = parsed;
    } else if (key == "hard_cell") {
      hard_cell_color_ = parsed;
    } else if (key == "wall_cell") {
      wall_cell_color_ = parsed;
    } else if (key == "factory_cell") {
      factory_cell_color_ = parsed;
    } else {
      log << "Неизвестный ключ '" << key << "' в строке " << line_number
          << ", строка пропущена.\n";
    }
  }

  return log.str();
}