#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

struct RobotStats {
  int max_health;
  int max_energy;
  int attack_power;
  int energy_cost;

  int exp_for_up;
  int bonus_hp;
  int bonus_en;
  int bonus_attack;

  float exp_up;

  float heal_mult;
  int radius_view;
};

struct levelConfig {
  int field_width;
  int field_lenght;
  int impassable_cell;

  int count_enemies;
  int count_factories;
  int spawn_rate_factory;
  int count_friend;

  int sub_en;
  int bonus_exp;

  RobotStats player_stats;
  RobotStats friend_stats;
  RobotStats enemy_stats;
};

#endif  // LEVEL_CONFIG_H