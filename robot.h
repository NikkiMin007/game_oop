#ifndef ROBOT_H
#define ROBOT_H

enum class Type_robot { Player, Enemy };

class Robot {
  int health;
  int max_health;
  int attack_power;
  int energy;
  int max_energy;
  int experience_current;
  int experience_for_up;
  Type_robot type_robot;
  int x;
  int y;

 public:
  Robot(int init_max_health, int init_max_energy, int init_attack_power,
        Type_robot init_type_robot);

  void setHealth(int val);
  int getHealth() const;
  void setEnergy(int val);
  int getEnergy() const;
  Type_robot getType_robot() const;

  void setX(int new_X);
  int getX() const;

  void setY(int new_Y);
  int getY() const;

  void interaction(Robot& target);

  void addExperience(int Ex);
  void rankUp();
};

#endif  // ROBOT_H