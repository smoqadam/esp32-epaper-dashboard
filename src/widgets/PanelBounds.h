#pragma once

#include <Arduino.h>

struct PanelBounds {
  int16_t x;         // Top-left X (absolute)
  int16_t y;         // Top-left Y
  int16_t width;     // Width in pixels
  int16_t height;    // Height in pixels

  int16_t x2() const { return x + width; }
  int16_t y2() const { return y + height; }

  PanelBounds inset(int16_t dx, int16_t dy) const {
    return {static_cast<int16_t>(x + dx),
            static_cast<int16_t>(y + dy),
            static_cast<int16_t>(width - 2 * dx),
            static_cast<int16_t>(height - 2 * dy)};
  }
};
