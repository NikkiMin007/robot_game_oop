#include "factory.h"

FactoryRobot::FactoryRobot(int init_x, int init_y, int init_rate)
    : x_(init_x),  // ?
      y_(init_y),  // ?
      spawn_time_(init_rate),
      current_timer_(init_rate) {}

int FactoryRobot::Get_X() const { return x_; }
int FactoryRobot::Get_Y() const { return y_; }

bool FactoryRobot::Tick() {
  current_timer_--;

  if (current_timer_ <= 0) {
    current_timer_ = spawn_time_;
    return true;
  }
  return false;
}

int FactoryRobot::GetCurrentTime() const { return current_timer_; }

int FactoryRobot::GetSpawnTime() const { return spawn_time_; }

void FactoryRobot::SetCurrentTime(int timer) {
  if (timer >= 1 && timer <= spawn_time_) {
    current_timer_ = timer;
  }
}