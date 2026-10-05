#include "robot.h"

#include <iostream>

Robot::Robot(int init_max_health, int init_max_energy, int init_attack_power,
             Type_robot init_type_robot) {
  max_health = init_max_health;
  max_energy = init_max_energy;
  type_robot = init_type_robot;
  health = init_max_health;
  attack_power = init_attack_power;
  energy = init_max_energy;
  experience_current = 0;
  experience_for_up = 100;
  x = 0;
  y = 0;
}

void Robot::setHealth(int val) {
  if (val < 0) {
    this->health = 0;
  } else if (val > max_health) {
    this->health = max_health;
  } else {
    this->health = val;
  }
}

int Robot::getHealth() const { return health; }

void Robot::setEnergy(int val) {
  if (val < 0)
    this->energy = 0;
  else if (val < max_energy)
    this->energy = val;
  else
    this->energy = max_energy;
}

int Robot::getEnergy() const { return energy; }

Type_robot Robot::getType_robot() const { return type_robot; }

void Robot::setX(int new_X) { x = new_X; }

int Robot::getX() const { return x; }

void Robot::setY(int new_Y) { y = new_Y; }

int Robot::getY() const { return y; }

void Robot::interaction(Robot& target) {
  if (this->type_robot != target.getType_robot()) {
    target.setHealth(target.getHealth() - this->attack_power);
  } else {
    target.setHealth(target.getHealth() + this->attack_power / 2);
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

  setEnergy(max_energy);
  setHealth(max_health);
}