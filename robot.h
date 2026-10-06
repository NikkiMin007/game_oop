#ifndef ROBOT_H
#define ROBOT_H
#include "level_config.h"

enum class Type_robot { Player, Enemy, Friend };

class Robot {
  RobotStats stats;
  int health;
  int energy;
  int experience_current;
  Type_robot type_robot;
  int x;
  int y;

 public:
  Robot(const RobotStats& init_stats, Type_robot init_type_robot);

  void setHealth(int val);
  int getHealth() const;
  void setEnergy(int val);
  int getEnergy() const;
  int getAttack() const;
  Type_robot getType_robot() const;

  void setX(int new_X);
  int getX() const;

  void setY(int new_Y);
  int getY() const;

  void interaction(Robot& target);

  bool addExperience(int Ex);
  void rankUp();

  int getRadiusView() const;
};

#endif  // ROBOT_H