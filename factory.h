#ifndef FACTORY_H
#define FACTORY_H

class FactoryRobot {
 private:
  int x;
  int y;

  int spawn_time;
  int current_timer;

 public:
  FactoryRobot(int init_x, int init_y, int init_rate);
  int get_X() const;
  int get_Y() const;

  bool tick();
};

#endif  // FACTORY_H