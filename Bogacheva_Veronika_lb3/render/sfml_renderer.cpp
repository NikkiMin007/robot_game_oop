#include "sfml_renderer.h"

#include <string>

SfmlRenderer::SfmlRenderer(sf::RenderWindow& window, bool use_file_style,
                           const ConsoleMessenger* messenger)
    : window_(window), messenger_(messenger) {
  if (!font_.loadFromFile("ARIAL.TTF")) {
    font_.loadFromFile("C:/Windows/Fonts/arial.ttf");
  }
  SetUseFileStyle(use_file_style);
}

void SfmlRenderer::SetMessenger(const ConsoleMessenger* messenger) {
  messenger_ = messenger;
}

void SfmlRenderer::SetUseFileStyle(bool enabled) {
  style_config_.ResetToDefault();

  if (enabled) {
    std::string log = style_config_.LoadFromFile("visual_test.txt");
    if (!log.empty() && messenger_ != nullptr) {
      messenger_->PrintError("VISUAL", log);
    }
  } else if (messenger_ != nullptr) {
    messenger_->PrintError("VISUAL", "Выбрана стандартная визуализация.");
  }
}

void SfmlRenderer::NextDisplayMode() {
  switch (display_mode_) {
    case DisplayMode::Standard:
      display_mode_ = DisplayMode::Enemies;
      break;
    case DisplayMode::Enemies:
      display_mode_ = DisplayMode::Impassable;
      break;
    case DisplayMode::Impassable:
      display_mode_ = DisplayMode::StatusCells;
      break;
    case DisplayMode::StatusCells:
      display_mode_ = DisplayMode::Standard;
      break;
  }
}

void SfmlRenderer::DrawRobot(const Robot& robot, sf::Color color,
                             float cell_size, float y_offset, bool highlight) {
  float rx = robot.GetX() * cell_size;
  float ry = robot.GetY() * cell_size + y_offset;

  if (highlight) {
    sf::RectangleShape frame(sf::Vector2f(cell_size - 1.f, cell_size - 1.f));
    frame.setPosition(rx, ry);
    frame.setFillColor(sf::Color::Transparent);
    frame.setOutlineThickness(OUTLINE_ENEMY);
    frame.setOutlineColor(sf::Color::Yellow);
    window_.draw(frame);
  }

  sf::RectangleShape track1(sf::Vector2f(cell_size * 0.8f, cell_size * 0.2f));
  track1.setFillColor(sf::Color(40, 40, 40));
  track1.setPosition(rx + cell_size * 0.1f, ry + cell_size * 0.1f);

  sf::RectangleShape track2(sf::Vector2f(cell_size * 0.8f, cell_size * 0.2f));
  track2.setFillColor(sf::Color(40, 40, 40));
  track2.setPosition(rx + cell_size * 0.1f, ry + cell_size * 0.7f);

  sf::RectangleShape body(sf::Vector2f(cell_size * 0.6f, cell_size * 0.6f));
  body.setFillColor(color);
  body.setPosition(rx + cell_size * 0.2f, ry + cell_size * 0.2f);

  sf::RectangleShape visor(sf::Vector2f(cell_size * 0.4f, cell_size * 0.15f));
  visor.setFillColor(sf::Color::Cyan);
  visor.setPosition(rx + cell_size * 0.3f, ry + cell_size * 0.25f);

  window_.draw(track1);
  window_.draw(track2);
  window_.draw(body);
  window_.draw(visor);

  std::string statuses = robot.GetStatuses();
  if (statuses != "None" && !statuses.empty()) {
    sf::Text status_text;
    status_text.setFont(font_);
    status_text.setCharacterSize(STATUS_FONT_SIZE);
    status_text.setFillColor(style_config_.GetStatusTextColor());
    status_text.setOutlineColor(sf::Color::Black);
    status_text.setOutlineThickness(1.f);
    status_text.setPosition(rx, ry - 14.f);
    status_text.setString(statuses);
    window_.draw(status_text);
  }
}

void SfmlRenderer::Draw(const Field& field, const Robot& player,
                        const std::vector<Robot>& enemies,
                        const std::vector<Robot>& friends) {
  window_.clear(sf::Color(20, 20, 20));

  int px = player.GetX();
  int py = player.GetY();
  int r_sq = player.GetRadiusView() * player.GetRadiusView();

  const sf::Color wall_color = style_config_.GetWallCellColor();
  const sf::Color factory_color = style_config_.GetFactoryCellColor();
  const sf::Color hard_color = style_config_.GetHardCellColor();
  const sf::Color normal_color = style_config_.GetNormalCellColor();

  for (int y = 0; y < field.GetLenght(); ++y) {
    for (int x = 0; x < field.GetWidth(); ++x) {
      sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 1.f, CELL_SIZE - 1.f));
      rect.setPosition(x * CELL_SIZE, y * CELL_SIZE + UI_OFFSET);

      int dist_sq = (x - px) * (x - px) + (y - py) * (y - py);
      bool in_view = (dist_sq <= r_sq);
      bool explored = field.GetCell(x, y).IsExplored();
      Passability type = field.GetCell(x, y).GetType();

      if (in_view) {
        if (type == Passability::Impassable) {
          rect.setFillColor(wall_color);
        } else if (type == Passability::Factory) {
          rect.setFillColor(factory_color);
        } else if (type == Passability::Hard) {
          rect.setFillColor(hard_color);
        } else {
          rect.setFillColor(normal_color);
        }
      } else if (explored) {
        if (type == Passability::Impassable) {
          sf::Color dim_wall = wall_color;
          dim_wall.r /= 2;
          dim_wall.g /= 2;
          dim_wall.b /= 2;
          rect.setFillColor(dim_wall);
        } else if (type == Passability::Factory) {
          sf::Color dim_factory = factory_color;
          dim_factory.r /= 2;
          dim_factory.g /= 2;
          dim_factory.b /= 2;
          rect.setFillColor(dim_factory);
        } else {
          rect.setFillColor(sf::Color::Black);
        }
      } else {
        rect.setFillColor(sf::Color::Black);
      }

      if (display_mode_ == DisplayMode::Impassable &&
          type == Passability::Impassable && (in_view || explored)) {
        rect.setOutlineThickness(OUTLINE_WALL);
        rect.setOutlineColor(sf::Color::Red);
      }

      window_.draw(rect);

      if (display_mode_ == DisplayMode::StatusCells && in_view &&
          !field.GetCell(x, y).GetStatus().empty()) {
        sf::Text star("*", font_, STAR_FONT_SIZE);
        star.setFillColor(sf::Color::Yellow);
        star.setOutlineColor(sf::Color::Black);
        star.setOutlineThickness(1.f);
        star.setPosition(x * CELL_SIZE + 13.f, y * CELL_SIZE + UI_OFFSET + 2.f);
        window_.draw(star);
      }
    }
  }

  for (const auto& enemy : enemies) {
    int dist_sq = (enemy.GetX() - px) * (enemy.GetX() - px) +
                  (enemy.GetY() - py) * (enemy.GetY() - py);
    if (dist_sq <= r_sq) {
      bool highlight = (display_mode_ == DisplayMode::Enemies);
      DrawRobot(enemy, sf::Color(200, 40, 40), CELL_SIZE, UI_OFFSET, highlight);
    }
  }

  for (const auto& f : friends) {
    int dist_sq =
        (f.GetX() - px) * (f.GetX() - px) + (f.GetY() - py) * (f.GetY() - py);
    if (dist_sq <= r_sq) {
      DrawRobot(f, sf::Color(40, 100, 200), CELL_SIZE, UI_OFFSET, false);
    }
  }

  DrawRobot(player, sf::Color(220, 200, 30), CELL_SIZE, UI_OFFSET, false);

  sf::RectangleShape ui_bg(
      sf::Vector2f(static_cast<float>(WINDOW_WIDTH), UI_OFFSET));
  ui_bg.setFillColor(sf::Color::Black);
  window_.draw(ui_bg);

  std::string mode_name = "Standard";
  if (display_mode_ == DisplayMode::Enemies) {
    mode_name = "Enemies";
  } else if (display_mode_ == DisplayMode::Impassable) {
    mode_name = "Walls";
  } else if (display_mode_ == DisplayMode::StatusCells) {
    mode_name = "Statuses";
  }

  sf::Text ui_text;
  ui_text.setFont(font_);
  ui_text.setCharacterSize(UI_FONT_SIZE);
  ui_text.setFillColor(style_config_.GetUiTextColor());
  ui_text.setPosition(10.f, 4.f);
  ui_text.setString("HP: " + std::to_string(player.GetHealth()) +
                    " | EN: " + std::to_string(player.GetEnergy()) +
                    " | AP: " + std::to_string(player.GetCurrentAP()) + "/" +
                    std::to_string(player.GetSpeed()) + " | ENEMIES: " +
                    std::to_string(enemies.size()) + "\nMODE: " + mode_name +
                    " | STATUS: " + player.GetStatuses());
  window_.draw(ui_text);

  if (player.GetHealth() <= 0) {
    sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(WINDOW_WIDTH),
                                            static_cast<float>(WINDOW_HEIGHT)));
    overlay.setFillColor(sf::Color(150, 0, 0, 150));
    window_.draw(overlay);

    sf::Text text("GAME OVER", font_, END_FONT_SIZE);
    text.setFillColor(sf::Color::Red);
    text.setPosition(120.f, 290.f);
    window_.draw(text);
  } else if (enemies.empty()) {
    sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(WINDOW_WIDTH),
                                            static_cast<float>(WINDOW_HEIGHT)));
    overlay.setFillColor(sf::Color(0, 150, 0, 150));
    window_.draw(overlay);

    sf::Text text("VICTORY!", font_, END_FONT_SIZE);
    text.setFillColor(sf::Color::Yellow);
    text.setPosition(160.f, 290.f);
    window_.draw(text);
  }
}