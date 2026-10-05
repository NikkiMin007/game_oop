#include "console_renderer.h"

#include <iostream>

void ConsoleRenderer::draw(const Field& field, const Robot& player,
                           const std::vector<Robot>& enemies) {
  std::cout << "\n --GAME FIELD--\n";

  for (int y = 0; y < field.getWidth(); ++y) {
    for (int x = 0; x < field.getLenght(); ++x) {
      bool is_player = (player.getX() == x && player.getY() == y);
      bool is_enemy = false;

      for (const auto& enemy : enemies) {
        if (enemy.getX() == x && enemy.getY() == y) {
          is_enemy = true;
          break;
        }
      }

      if (is_player) {
        std::cout << " P ";
      } else if (is_enemy) {
        std::cout << " E ";
      } else {
        if (field.getCell(x, y).getType() == Passability::Impassable) {
          std::cout << " # ";
        } else if (field.getCell(x, y).getType() == Passability::Factory) {
          std::cout << " $ ";
        } else {
          std::cout << " . ";
        }
      }
    }
    std::cout << "\n";
  }

  std::cout << "Player HP: " << player.getHealth()
            << " | EN: " << player.getEnergy() << "\n";
}