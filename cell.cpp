#include "cell.h"

Cell::Cell(Passability init_type) : type(init_type) {}

Passability Cell::getType() const { return this->type; }

bool Cell::isPassable() const {
  if (type == Passability::Impassable || type == Passability::Factory) {
    return false;
  } else
    return true;
}
