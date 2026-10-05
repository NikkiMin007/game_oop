#ifndef CELL_H
#define CELL_H

enum class Passability { Normal, Hard, Impassable, Factory };

class Cell {
  Passability type;

 public:
  explicit Cell(Passability init_type = Passability::Normal);
  Passability getType() const;

  bool isPassable() const;
};

#endif  // CELL_H