#include "game_controller.h"
#include "level_config.h"

int main() {
  LevelConfig level_1 = {15,
                         15,
                         30,
                         30,
                         5,
                         1,
                         7,
                         3,
                         2,
                         30,
                         1,
                         2,
                         {100, 80, 20, 3, 100, 50, 8, 10, 1.5f, 0.5f, 2, 3},
                         {60, 30, 15, 5, 50, 10, 5, 5, 1.2f, 0.5f, 1, 2},
                         {50, 20, 10, 5, 50, 10, 5, 5, 1.2f, 0.5f, 1, 2}};

  GameController controller(level_1);
  controller.Run();

  return 0;
}