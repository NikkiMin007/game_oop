#ifndef Game_H
#define Game_H

#include <vector>

#include "Irenderer.h"
#include "console_renderer.h"
#include "factory.h"
#include "field.h"
#include "level_config.h"
#include "robot.h"

class Game {
  levelConfig current_config;
  Field game_field;
  Robot player;
  std::vector<Robot> enemies;
  std::vector<FactoryRobot> factories;
  std::vector<Robot> friends;

  Robot* getRobot(int x, int y);

  void spawner_enemies(int count);

  void spawner_friends(int count);

  void spawnerCell(int count);

  void spawn_factories(int count);

  Irenderer* renderer;

 public:
  Game(const levelConfig& config, Irenderer* init_renderer);

  bool move_robot(Robot& actor, int dx, int dy);

  void play();
};

#endif  // GAME_H