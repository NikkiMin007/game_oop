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

  float heap_mult;
};

struct levelConfig {
  //   // Field
  //   int field_width;
  //   int field_lenght;
  //   int impassable_cell;
  //   // Player
  //   int player_max_energy;
  //   int player_max_health;
  //   int player_damage;
  //   // Enemies
  //   int enemy_max_energy;
  //   int enemy_max_health;
  //   int enemy_damage;
  //   int count_enemies;
  //   // Factory
  //   int count_factories;
  //   int spawn_rate_factory;
  //   // interaction
  //   int add_EX;
  //   int add_HP;
  //   int add_en;
  //   int sub_en;
  //   // For Robot
  //   int ex_current;
  //   int ex_for_up;
  //   // friend
  //   int count_friend;
  //   int friend_max_health;
  //   int friend_max_energy;
  //   int friend_attack;
  int field_width;
  int field_lenght;
  int impassable_cell;
  int count_enemies;
  int count_factories;
  int spawn_rate_factory;
  int count_friend;
};

#endif  // LEVEL_CONFIG_H