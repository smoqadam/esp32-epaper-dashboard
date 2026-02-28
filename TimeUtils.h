#pragma once

#include <Arduino.h>

struct DateTimeLabels {
  String dayLine;
  String dateLine;
  String timeLine;
  bool valid;
};

void ConfigureLocalClock();
String FormatLocalNow();
DateTimeLabels GetDateTimeLabels();
