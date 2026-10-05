#include "Game.h"

#include <iostream>
#include <random>

Game::Game(int init_field_width, int init_field_lenght,
           Irenderer* init_renderer)
    : game_field(init_field_width, init_field_lenght),
      player(100, 50, 20, Type_robot::Player),
      renderer(init_renderer) {
  player.setX(0);
  player.setY(0);

  spawner(3);
}

Robot* Game::getRobot(int target_x, int target_y) {
  if (player.getX() == target_x && player.getY() == target_y) return &player;

  for (auto& enemy : enemies) {
    if (enemy.getX() == target_x && enemy.getY() == target_y) {
      return &enemy;
    }
  }

  return nullptr;
}

void Game::spawner(int count) {
  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_int_distribution<int> distX(0, game_field.getWidth() - 1);
  std::uniform_int_distribution<int> distY(0, game_field.getLenght() - 1);

  int spawned = 0;

  while (spawned < count) {
    int rand_X = distX(gen);
    int rand_Y = distY(gen);

    if (game_field.getCell(rand_X, rand_Y).isPassable() &&
        getRobot(rand_X, rand_Y) == nullptr) {
      Robot new_enemy(50, 20, 10, Type_robot::Enemy);
      new_enemy.setX(rand_X);
      new_enemy.setY(rand_Y);

      enemies.push_back(new_enemy);

      spawned++;
    }
  }
}

bool Game::move_robot(Robot& actor, int dx, int dy) {
  int val_X = actor.getX() + dx;
  int val_Y = actor.getY() + dy;

  if (!game_field.isValidateCoordinate(val_X, val_Y)) {
    return false;
  }

  if (!game_field.getCell(val_X, val_Y).isPassable()) {
    return false;
  }

  Robot* occupied = getRobot(val_X, val_Y);
  if (occupied != nullptr) {
    actor.interaction(*occupied);
    return true;
  }

  actor.setX(val_X);
  actor.setY(val_Y);
  return true;
}

void Game::play() {
  bool game_over = false;
  while (!game_over) {
    // render
    renderer->draw(game_field, player, enemies);

    char move;
    std::cin >> move;

    int dx = 0;
    int dy = 0;

    switch (move) {
      case 'w':
        dy = -1;
        break;
      case 'a':
        dx = -1;
        break;
      case 'd':
        dx = 1;
        break;
      case 's':
        dy = 1;
        break;
      case 'W':
        dy = -1;
        break;
      case 'A':
        dx = -1;
        break;
      case 'D':
        dx = 1;
        break;
      case 'S':
        dy = 1;
        break;
      default:
        std::cout << "Invalid command\n";
        continue;
    }

    bool move_res = move_robot(player, dx, dy);
    if (!move_res) {
      std::cout << "Passage prohibited. Obstacle or edge of the field.\n";
    }
    for (auto it = enemies.begin(); it != enemies.end();) {
      if (it->getHealth() <= 0) {
        player.addExperience(50);
        it = enemies.erase(it);
      } else {
        ++it;
      }
    }

    if (enemies.empty()) {
      renderer->draw(game_field, player, enemies);
      std::cout << "\n--Victory! Level cleared.--\n";
      game_over = true;
      break;
    }

    for (auto& enemy : enemies) {
      int ex = 0;
      int ey = 0;

      if (player.getX() > enemy.getX()) {
        ex = 1;
      } else if (player.getX() < enemy.getX()) {
        ex = -1;
      } else if (player.getY() > enemy.getY()) {
        ey = 1;
      } else if (player.getY() < enemy.getY()) {
        ey = -1;
      }
      move_robot(enemy, ex, ey);
    }
    if (player.getHealth() <= 0) {
      renderer->draw(game_field, player, enemies);
      std::cout << "\n--Game over--\n";
      game_over = true;
      break;
    }
    player.setEnergy(player.getEnergy() + 5);
    for (auto& enemy : enemies) {
      enemy.setEnergy(enemy.getEnergy() + 5);
    }
  }
}