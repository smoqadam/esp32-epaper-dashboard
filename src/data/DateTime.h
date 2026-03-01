#pragma once

#include <Arduino.h>

struct DateTime {
  bool valid = false;
  uint16_t year = 0;
  uint8_t month = 0;   // 1-12
  uint8_t day = 0;     // 1-31
  uint8_t hour = 0;    // 0-23
  uint8_t minute = 0;  // 0-59
  uint8_t weekday = 0; // 0=Sunday
  bool isDst = false;

  String DayName() const;
  String MonthAbbrev() const;
  String DateString() const;
  String TimeString(const char* tzAbbrev = nullptr) const;
};

void ConfigureLocalClock();
DateTime GetLocalDateTime();
String FormatLocalNow();
