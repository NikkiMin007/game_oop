#include "factory.h"

FactoryRobot::FactoryRobot(int init_x, int init_y, int init_rate)
    : x(init_x), y(init_y), spawn_time(init_rate), current_timer(init_rate) {}

int FactoryRobot::get_X() const { return x; }
int FactoryRobot::get_Y() const { return y; }

bool FactoryRobot::tick() {
  current_timer--;

  if (current_timer <= 0) {
    current_timer = spawn_time;
    return true;
  }
  return false;
}
