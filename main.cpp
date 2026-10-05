#include <iostream>

#include "console_renderer.h"
#include "game.h"

int main() {
  ConsoleRenderer console_view;

  levelConfig level_1 = {
      // 1. Настройки поля (width, lenght, impassable_cell)
      10,
      10,
      5,

      // 2. Настройки спавна (enemies, factories, rate, friends)
      3,
      1,
      7,
      2,

      // 3. Глобальные настройки (sub_en, bonus_exp)
      2,
      50,

      // 4. player_stats {hp, en, atk, cost, exp_for_up, b_hp, b_en, b_atk,
      // exp_up, heal_mult}
      {100, 50, 20, 5, 100, 50, 15, 10, 1.5f, 0.5f},

      // 5. friend_stats (Внимание: у тебя в структуре они теперь идут ДО
      // врагов!)
      {60, 30, 15, 5, 50, 10, 5, 5, 1.2f, 0.5f},

      // 6. enemy_stats
      {50, 20, 10, 5, 50, 10, 5, 5, 1.2f, 0.5f}};
  Game my_game(level_1, &console_view);

  my_game.play();

  std::cout << "\nEnter for exit\n";
  std::cin.ignore(32767, '\n');

  std::cin.get();

  return 0;
}