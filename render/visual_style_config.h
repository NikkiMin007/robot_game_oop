#ifndef VISUAL_STYLE_CONFIG_H
#define VISUAL_STYLE_CONFIG_H

#include <SFML/Graphics.hpp>
#include <string>

class VisualStyleConfig {
 private:
  sf::Color ui_text_color_ = sf::Color::White;  // цвет текста интерфейса
  sf::Color status_text_color_ =
      sf::Color::White;  // цвет подписей статусов над роботами
  sf::Color normal_cell_color_ = sf::Color(50, 120, 50);  // цвет обычной клетки
  sf::Color hard_cell_color_ = sf::Color(139, 69, 19);    // цвет сложной клетки
  sf::Color wall_cell_color_ = sf::Color(100, 100, 100);  // цвет стены
  sf::Color factory_cell_color_ = sf::Color(148, 0, 211);  // цвет фабрики

  bool ParseColor(const std::string& name, sf::Color& out_color)
      const;  // переводит название цвета в sf::Color

 public:
  VisualStyleConfig() = default;

  void ResetToDefault();  // сбрасывает цвета к стандартным
  std::string LoadFromFile(
      const std::string& filepath);  // загружает цвета из файла, возвращает
                                     // текст ошибок если были

  sf::Color GetUiTextColor() const { return ui_text_color_; }
  sf::Color GetStatusTextColor() const { return status_text_color_; }
  sf::Color GetNormalCellColor() const { return normal_cell_color_; }
  sf::Color GetHardCellColor() const { return hard_cell_color_; }
  sf::Color GetWallCellColor() const { return wall_cell_color_; }
  sf::Color GetFactoryCellColor() const { return factory_cell_color_; }
};

#endif  // VISUAL_STYLE_CONFIG_H