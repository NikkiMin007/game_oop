#ifndef CONSOLE_RENDERER_H
#define CONSOLE_RENDERER_H

#include "Irenderer.h"

class ConsoleRenderer : public Irenderer {
 public:
  void draw(const Field& field, const Robot& player,
            const std::vector<Robot>& enemies,
            const std::vector<Robot>& friends) override;
};

#endif  // CONSOLE_RENDERER_H