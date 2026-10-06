#include "console_renderer.h"

#include <iostream>

void ConsoleRenderer::draw(const Field& field, const Robot& player,
                           const std::vector<Robot>& enemies,
                           const std::vector<Robot>& friends) {
  std::cout << "\n --GAME FIELD--\n";

  for (int y = 0; y < field.getWidth(); ++y) {
    for (int x = 0; x < field.getLenght(); ++x) {
      bool is_explored = (((player.getX() - x) * (player.getX() - x) +
                           (player.getY() - y) * (player.getY() - y)) <=
                          player.getRadiusView() * player.getRadiusView());
      const Cell& current_cell = field.getCell(x, y);
      if (is_explored) {
        bool is_player = (player.getX() == x && player.getY() == y);
        bool is_enemy = false;

        for (const auto& enemy : enemies) {
          if (enemy.getX() == x && enemy.getY() == y) {
            is_enemy = true;
            break;
          }
        }

        bool is_friend = false;
        for (const auto& friend_r : friends) {
          if (friend_r.getX() == x && friend_r.getY() == y) {
            is_friend = true;
            break;
          }
        }

        if (is_player) {
          std::cout << " P ";
        } else if (is_enemy) {
          std::cout << " E ";
        } else if (is_friend) {
          std::cout << " F ";
        } else {
          if (field.getCell(x, y).getType() == Passability::Impassable) {
            std::cout << " # ";
          } else if (field.getCell(x, y).getType() == Passability::Factory) {
            std::cout << " $ ";
          } else {
            std::cout << " . ";
          }
        }
      } else if (field.getCell(x, y).isExplored()) {
        if (field.getCell(x, y).getType() == Passability::Impassable) {
          std::cout << " # ";
        } else if (field.getCell(x, y).getType() == Passability::Factory) {
          std::cout << " $ ";
        } else {
          std::cout << " . ";
        }
      } else {
        std::cout << " ? ";
      }
    }
    std::cout << "\n";
  }

  std::cout << "Player HP: " << player.getHealth()
            << " | EN: " << player.getEnergy() << "\n";
}