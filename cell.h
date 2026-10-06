#ifndef CELL_H
#define CELL_H

enum class Passability { Normal, Hard, Impassable, Factory };

class Cell {
  Passability type;
  bool explored;

 public:
  explicit Cell(Passability init_type = Passability::Normal);
  Passability getType() const;
  void setType(Passability new_type);

  bool isPassable() const;

  bool isExplored() const;
  void setExplored(bool state);
};

#endif  // CELL_H