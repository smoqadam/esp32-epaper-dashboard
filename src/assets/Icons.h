#pragma once

#include <Arduino.h>

#include "../data/DataModels.h"

struct IconAsset {
  const unsigned char* data;
  uint16_t width;
  uint16_t height;
};

const IconAsset& GetIconForCode(uint16_t conditionCode);
