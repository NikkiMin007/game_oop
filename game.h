#ifndef Game_H
#define Game_H

#include <vector>

#include "Irenderer.h"
#include "console_renderer.h"
#include "field.h"
#include "robot.h"

class Game {
  Field game_field;
  Robot player;
  std::vector<Robot> enemies;

  Robot* getRobot(int x, int y);

  void spawner(int count);

  Irenderer* renderer;

 public:
  Game(int init_field_width, int init_field_lenght, Irenderer* init_renderer);

  bool move_robot(Robot& actor, int dx, int dy);

  void play();
};

#endif  // Game_H