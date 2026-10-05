#ifndef IRENDERER_H
#define IRENDERER_H

#include <vector>

#include "field.h"
#include "robot.h"

class Irenderer {
 public:
  virtual void draw(const Field& field, const Robot& player,
                    const std::vector<Robot>& enemies,
                    const std::vector<Robot>& friends) = 0;
};

#endif  // IRENDERER_H