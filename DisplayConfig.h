#pragma once

#include <Arduino.h>
#include <GxEPD2_BW.h>

// Pin assignments for the 4.2" GDEY042T81 e-paper panel.
namespace DisplayPins {
constexpr uint8_t kCS = 5;
constexpr uint8_t kDC = 27;
constexpr uint8_t kRST = 26;
constexpr uint8_t kBUSY = 25;
}  // namespace DisplayPins

using DisplayDriver =
    GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT>;
