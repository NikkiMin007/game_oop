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
    int heal_this =
        static_cast<int>(this->stats.attack_power * this->stats.heal_mult);
    int heal_target =
        static_cast<int>(target.stats.attack_power * target.stats.heal_mult);
    target.setHealth(target.getHealth() + heal_this);
    this->setHealth(this->getHealth() + heal_target);
  } else if (this->type_robot == Type_robot::Enemy &&
             target.getType_robot() == Type_robot::Enemy) {
    int heal_this =
        static_cast<int>(this->stats.attack_power * this->stats.heal_mult);
    int heal_target =
        static_cast<int>(target.stats.attack_power * target.stats.heal_mult);
    target.setHealth(target.getHealth() + heal_this);
    this->setHealth(this->getHealth() + heal_target);
  } else {
    if (this->getEnergy() >= this->stats.energy_cost) {
      target.setHealth(target.getHealth() - this->stats.attack_power);
      this->setEnergy(this->getEnergy() - this->stats.energy_cost);
    } else {
      target.setHealth(target.getHealth() - (this->stats.attack_power / 3));
    }
  }
}
bool Robot::addExperience(int gained_experience) {
  bool is_runk_up = false;
  if (gained_experience >= 0) experience_current += gained_experience;
  if (experience_current >= stats.exp_for_up) {
    rankUp();
    is_runk_up = true;
  }
  return is_runk_up;
}

void Robot::rankUp() {
  experience_current -= stats.exp_for_up;
  stats.exp_for_up = static_cast<int>(stats.exp_for_up * stats.exp_up);

  stats.max_health += stats.bonus_hp;
  stats.max_energy += stats.bonus_en;
  stats.attack_power += stats.bonus_attack;

  setEnergy(stats.max_energy);
  setHealth(stats.max_health);
}

int Robot::getRadiusView() const{
  return stats.radius_view;
}