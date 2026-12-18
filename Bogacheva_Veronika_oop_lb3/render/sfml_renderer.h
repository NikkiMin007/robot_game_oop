#ifndef SFML_RENDERER_H
#define SFML_RENDERER_H

#define CELL_SIZE 40.f
#define UI_OFFSET 50.f
#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 650
#define UI_FONT_SIZE 16
#define STATUS_FONT_SIZE 12
#define STAR_FONT_SIZE 28
#define END_FONT_SIZE 54
#define OUTLINE_WALL -2.f
#define OUTLINE_ENEMY -3.f

#include <SFML/Graphics.hpp>
#include <string>

#include "console_messenger.h"
#include "irenderer.h"
#include "visual_style_config.h"

class SfmlRenderer : public IRenderer {
 private:
  enum class DisplayMode {
    Standard,
    Enemies,
    Impassable,
    StatusCells
  };  // режимы подсветки сканера

  DisplayMode display_mode_ =
      DisplayMode::Standard;  // текущий режим отображения

  sf::RenderWindow& window_;        // ссылка на окно отрисовки
  sf::Font font_;                   // шрифт для текста и статусов
  VisualStyleConfig style_config_;  // конфиг цветов
  const ConsoleMessenger* messenger_ =
      nullptr;  // для вывода логов загрузки стиля

  void DrawRobot(const Robot& robot, sf::Color color, float cell_size,
                 float y_offset,
                 bool highlight = false);  // рисует одного робота и его статусы

 public:
  SfmlRenderer(
      sf::RenderWindow& window, bool use_file_style = true,
      const ConsoleMessenger* messenger = nullptr);  // конструктор рендера

  void SetMessenger(
      const ConsoleMessenger* messenger);  // задает объект для вывода сообщений
  void SetUseFileStyle(
      bool enabled);  // включает/выключает загрузку цветов из файла

  void Draw(
      const Field& field, const Robot& player,
      const std::vector<Robot>& enemies,
      const std::vector<Robot>& friends) override;  // рисует поле, роботов и UI

  void NextDisplayMode();  // переключает режим сканера по кругу (Tab)
};

#endif  // SFML_RENDERER_H