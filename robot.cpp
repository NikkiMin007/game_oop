#include "robot.h"

#include <iostream>

Robot::Robot(const RobotStats& init_stats, Type_robot init_type_robot) {
  stats = init_stats;
  type_robot = init_type_robot;

  health = stats.max_health;
  energy = stats.max_energy;

  experience_current = 0;

  x = 0;
  y = 0;
}

void Robot::setHealth(int val) {
  if (val < 0) {
    this->health = 0;
  } else if (val > stats.max_health) {
    this->health = stats.max_health;
  } else {
    this->health = val;
  }
}

int Robot::getHealth() const { return health; }

void Robot::setEnergy(int val) {
  if (val < 0)
    this->energy = 0;
  else if (val < stats.max_energy)
    this->energy = val;
  else
    this->energy = stats.max_energy;
}

int Robot::getEnergy() const { return energy; }

Type_robot Robot::getType_robot() const { return type_robot; }

void Robot::setX(int new_X) { x = new_X; }

int Robot::getX() const { return x; }

void Robot::setY(int new_Y) { y = new_Y; }

int Robot::getY() const { return y; }

int Robot::getAttack() const { return stats.attack_power; }

void Robot::interaction(Robot& target) {
  if ((this->type_robot == Type_robot::Player ||
       this->type_robot == Type_robot::Friend) &&
      (target.getType_robot() == Type_robot::Player ||
       target.getType_robot() == Type_robot::Friend)) {
        int heal  = static_cast<int>(this->stats.attack_power*this->stats.heap_mult);
    target.setHealth(target.getHealth() + this->stats.attack_power / 2);
    this->setHealth(this->getHealth() + target.getAttack() / 2);
  } else if (this->type_robot == Type_robot::Enemy &&
             target.getType_robot() == Type_robot::Enemy) {
    target.setHealth(target.getHealth() + this->stats.attack_power / 2);
    this->setHealth(this->getHealth() + target.getAttack() / 2);
  } else {
    target.setHealth(target.getHealth() - this->getAttack());
    this->setEnergy(this->getEnergy() -)
  }
}
void Robot::addExperience(int gained_experience) {
  if (gained_experience >= 0) experience_current += gained_experience;
  if (experience_current >= experience_for_up) rankUp();
}

void Robot::rankUp() {
  experience_current -= experience_for_up;
  experience_for_up = static_cast<int>(experience_for_up * 1.5);

  max_health += 50;
  max_energy += 15;
  attack_power += 10;
  И setEnergy(max_energy);
  setHealth(max_health);
}