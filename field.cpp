#include "Field.h"

Field::Field(int init_width, int init_lenght)
    : width(init_width < 10 ? 10 : (init_width > 50 ? 50 : init_width)),
      lenght(init_lenght < 10 ? 10 : (init_lenght > 50 ? 50 : init_lenght)),
      grid(width, std::vector<Cell>(lenght)) {}

int Field::getWidth() const { return width; }

int Field::getLenght() const { return lenght; }

bool Field::isValidateCoordinate(int x, int y) const {
  if (x >= 0 && x < width && y >= 0 && y < lenght)
    return true;
  else {
    return false;
  }
}

Cell& Field::getCell(int x, int y) {
  if (!isValidateCoordinate(x, y))
    return grid[0][0];
  else
    return grid[x][y];
}

const Cell& Field::getCell(int x, int y) const {
  if (!isValidateCoordinate(x, y))
    return grid[0][0];
  else
    return grid[x][y];
}