#pragma once

#include <Arduino.h>

struct UtcHeaderLabels {
  String dayLine;
  String dateLine;
  String timeLine;
  bool valid;
};

void ConfigureUtcClock();
String FormatUtcNow();
UtcHeaderLabels GetUtcHeaderLabels();
