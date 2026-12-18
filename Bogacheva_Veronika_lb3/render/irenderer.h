#ifndef IRENDERER_H
#define IRENDERER_H

#include <vector>

#include "field.h"
#include "robot.h"

// интерфейс для отрисовки игры, чтобы логика не зависела от SFML
class IRenderer {
 public:
  virtual ~IRenderer() = default;
  virtual void Draw(const Field& field, const Robot& player,
                    const std::vector<Robot>& enemies,
                    const std::vector<Robot>& friends) = 0;  // нарисовать кадр
};

#endif  // IRENDERER_H