#include "cell.h"

Cell::Cell(Passability init_type) : type(init_type), explored(false) {}

Passability Cell::getType() const { return this->type; }

bool Cell::isPassable() const {
  if (type == Passability::Impassable || type == Passability::Factory) {
    return false;
  } else
    return true;
}

void Cell::setType(Passability new_type) { type = new_type; }

bool Cell::isExplored() const { return explored; }

void Cell::setExplored(bool state) { explored = state; }