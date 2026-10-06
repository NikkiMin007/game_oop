#include "Game.h"

#include <iostream>
#include <random>

Game::Game(const levelConfig& config, Irenderer* init_renderer)
    : current_config(config),
      game_field(config.field_width, config.field_lenght),
      player(config.player_stats, Type_robot::Player),
      renderer(init_renderer) {
  player.setX(0);
  player.setY(0);

  spawnerCell(config.impassable_cell);
  spawn_factories(config.count_factories);
  spawner_enemies(config.count_enemies);
  spawner_friends(config.count_friend);
}

Robot* Game::getRobot(int target_x, int target_y) {
  if (player.getX() == target_x && player.getY() == target_y) return &player;
  for (auto& friend_r : friends) {
    if (friend_r.getX() == target_x && friend_r.getY() == target_y) {
      return &friend_r;
    }
  }
  for (auto& enemy : enemies) {
    if (enemy.getX() == target_x && enemy.getY() == target_y) {
      return &enemy;
    }
  }

  return nullptr;
}

void Game::spawner_enemies(int count) {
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
      Robot new_enemy(current_config.enemy_stats, Type_robot::Enemy);
      new_enemy.setX(rand_X);
      new_enemy.setY(rand_Y);

      enemies.push_back(new_enemy);

      spawned++;
    }
  }
}

void Game::spawnerCell(int count) {
  if (count >= game_field.getLenght() * game_field.getWidth() / 2) {
    count = game_field.getLenght() * game_field.getWidth() / 2;
  } else if (count < 0) {
    count = 0;
  }
  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_int_distribution<int> distX(0, game_field.getWidth() - 1);
  std::uniform_int_distribution<int> distY(0, game_field.getLenght() - 1);

  int spawned = 0;

  while (spawned < count) {
    int rand_X = distX(gen);
    int rand_Y = distY(gen);

    if ((rand_Y == 0 && rand_X == 0) ||
        (!game_field.getCell(rand_X, rand_Y).isPassable())) {
      continue;
    } else {
      game_field.getCell(rand_X, rand_Y).setType(Passability::Impassable);
      spawned++;
    }
  }
}

void Game::spawn_factories(int count) {
  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_int_distribution<int> distX(0, game_field.getWidth() - 2);
  std::uniform_int_distribution<int> distY(0, game_field.getLenght() - 2);

  int spawned = 0;

  while (spawned < count) {
    int rx = distX(gen);
    int ry = distY(gen);

    if ((game_field.getCell(rx, ry).getType() == Passability::Normal &&
         game_field.getCell(rx + 1, ry).getType() == Passability::Normal &&
         game_field.getCell(rx, ry + 1).getType() == Passability::Normal &&
         game_field.getCell(rx + 1, ry + 1).getType() == Passability::Normal) ||
        (game_field.getCell(rx, ry).getType() == Passability::Hard &&
         game_field.getCell(rx + 1, ry).getType() == Passability::Hard &&
         game_field.getCell(rx, ry + 1).getType() == Passability::Hard &&
         game_field.getCell(rx + 1, ry + 1).getType() == Passability::Hard)) {
      game_field.getCell(rx, ry).setType(Passability::Factory);
      game_field.getCell(rx + 1, ry).setType(Passability::Factory);
      game_field.getCell(rx, ry + 1).setType(Passability::Factory);
      game_field.getCell(rx + 1, ry + 1).setType(Passability::Factory);

      factories.push_back(
          FactoryRobot(rx, ry, current_config.spawn_rate_factory));
      spawned++;
    }
  }
}

void Game::spawner_friends(int count) {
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
      Robot new_friend(current_config.friend_stats, Type_robot::Friend);
      new_friend.setX(rand_X);
      new_friend.setY(rand_Y);

      friends.push_back(new_friend);

      spawned++;
    }
  }
}

bool Game::move_robot(Robot& actor, int dx, int dy) {
  if (actor.getEnergy() < current_config.sub_en) {
    return false;
  }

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
  actor.setEnergy(actor.getEnergy() - current_config.sub_en);
  return true;
}

void Game::play() {
  bool game_over = false;
  while (!game_over) {
    // render
    int px = player.getX();
    int py = player.getY();

    for (int dy = -player.getRadiusView(); dy <= player.getRadiusView(); ++dy) {
      for (int dx = -player.getRadiusView(); dx <= player.getRadiusView();
           ++dx) {
        int check_x = px + dx;
        int check_y = py + dy;

        if (game_field.isValidateCoordinate(check_x, check_y)) {
          if ((dx * dx + dy * dy) <=
              (player.getRadiusView() * player.getRadiusView())) {
            game_field.getCell(check_x, check_y).setExplored(true);
          }
        }
      }
    }
    renderer->draw(game_field, player, enemies, friends);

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
      case 'q':
        std::cout << "Exit";
        return;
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
        if (player.addExperience(current_config.bonus_exp)) {
          std::cout << "\nRank increased!\n";
        }
        it = enemies.erase(it);
      } else {
        ++it;
      }
    }

    for (auto& friend_r : friends) {
      std::random_device rd;
      std::mt19937 gen(rd());

      std::uniform_int_distribution<int> distX(-1, 1);
      std::uniform_int_distribution<int> distY(-1, 1);

      int mx = distX(gen);
      int my = distY(gen);

      move_robot(friend_r, mx, my);
    }

    if (enemies.empty()) {
      renderer->draw(game_field, player, enemies, friends);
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
      renderer->draw(game_field, player, enemies, friends);
      std::cout << "\n--Game over--\n";
      game_over = true;
      break;
    }
    player.setEnergy(player.getEnergy() + current_config.bonus_exp);
    for (auto& friend_r : friends) {
      friend_r.setEnergy(friend_r.getEnergy() + current_config.bonus_exp);
    }
    for (auto& enemy : enemies) {
      enemy.setEnergy(enemy.getEnergy() + current_config.bonus_exp);
    }

    for (auto& factory : factories) {
      if (factory.tick()) {
        const int P_dx[12] = {-1, 0, 1, 2, 2, 2, 2, 1, 0, -1, -1, -1};
        const int P_dy[12] = {-1, -1, -1, -1, 0, 1, 2, 2, 2, 2, 1, 0};

        for (int i = 0; i < 12; ++i) {
          int check_x = factory.get_X() + P_dx[i];
          int check_y = factory.get_Y() + P_dy[i];

          if (game_field.isValidateCoordinate(check_x, check_y) &&
              game_field.getCell(check_x, check_y).isPassable() &&
              getRobot(check_x, check_y) == nullptr) {
            Robot new_enemy(current_config.enemy_stats, Type_robot::Enemy);
            new_enemy.setX(check_x);
            new_enemy.setY(check_y);
            enemies.push_back(new_enemy);

            break;
          }
        }
      }
    }
  }
}