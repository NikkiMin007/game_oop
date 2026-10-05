#ifndef FIELD_H
#define FIELD_H

#include <vector>

#include "cell.h"

class Field {
  int lenght;
  int width;

  std::vector<std::vector<Cell>> grid;

 public:
  Field(int init_lenght, int init_widht);
  int getWidth() const;
  int getLenght() const;

  bool isValidateCoordinate(int x, int y) const;
  Cell& getCell(int x, int y);
  const Cell& getCell(int x, int y) const;
};

#endif  // FIELD_H