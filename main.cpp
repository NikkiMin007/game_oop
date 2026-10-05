#include <iostream>

#include "console_renderer.h"
#include "game.h"

int main() {
  ConsoleRenderer console_view;

  Game my_game(10, 10, &console_view);

  my_game.play();

  std::cout << "\nEnter for exit\n";
  std::cin.ignore(32767, '\n');

  std::cin.get();

  return 0;
}