#include "DateTime.h"

#include <time.h>

namespace {

constexpr const char* kDayNames[] = {"SUNDAY",   "MONDAY",  "TUESDAY", "WEDNESDAY",
                                     "THURSDAY", "FRIDAY",  "SATURDAY"};
constexpr const char* kMonthAbbrev[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN",
                                        "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
constexpr const char* kBerlinTimezone = "CET-1CEST,M3.5.0,M10.5.0/3";

bool FetchLocalTm(struct tm* out_tm) {
  if (out_tm == nullptr) {
    return false;
  }
#if defined(ESP32)
  if (getLocalTime(out_tm, 1000)) {
    return true;
  }
#endif
  time_t now = time(nullptr);
  if (now <= 0) {
    return false;
  }
#if defined(ESP32)
  return localtime_r(&now, out_tm) != nullptr;
#else
  struct tm* tm_ptr = localtime(&now);
  if (tm_ptr == nullptr) {
    return false;
  }
  *out_tm = *tm_ptr;
  return true;
#endif
}

String TwoDigit(int value) {
  char buffer[3];
  snprintf(buffer, sizeof(buffer), "%02d", value);
  return String(buffer);
}

}  // namespace

String DateTime::DayName() const {
  if (!valid) {
    return String();
  }
  return String(kDayNames[weekday % 7]);
}

String DateTime::MonthAbbrev() const {
  if (!valid) {
    return String();
  }
  return String(kMonthAbbrev[(month - 1) % 12]);
}

String DateTime::DateString() const {
  if (!valid) {
    return String("-- -- ----");
  }
  return String(day) + " " + MonthAbbrev() + " " + String(year);
}

String DateTime::TimeString(const char* tzAbbrev) const {
  if (!valid) {
    return String("--:--");
  }
  String line = TwoDigit(hour) + ":" + TwoDigit(minute);
  if (tzAbbrev != nullptr) {
    line += " ";
    line += tzAbbrev;
  }
  
  return line;
}

void ConfigureLocalClock() {
#if defined(ESP32)
  configTzTime(kBerlinTimezone, "pool.ntp.org", "time.nist.gov",
               "time.google.com");
#endif
}

DateTime GetLocalDateTime() {
  struct tm timeinfo;
  if (!FetchLocalTm(&timeinfo)) {
    DateTime dt{};
    dt.valid = false;
    return dt;
  }

  DateTime dt;
  dt.valid = true;
  dt.year = static_cast<uint16_t>(timeinfo.tm_year + 1900);
  dt.month = static_cast<uint8_t>(timeinfo.tm_mon + 1);
  dt.day = static_cast<uint8_t>(timeinfo.tm_mday);
  dt.hour = static_cast<uint8_t>(timeinfo.tm_hour);
  dt.minute = static_cast<uint8_t>(timeinfo.tm_min);
  dt.weekday = static_cast<uint8_t>(timeinfo.tm_wday % 7);
  dt.isDst = timeinfo.tm_isdst > 0;
  return dt;
}

String FormatLocalNow() {
  DateTime dt = GetLocalDateTime();
  if (!dt.valid) {
    return String("Time unavailable");
  }
  return String(dt.year) + "-" + TwoDigit(dt.month) + "-" + TwoDigit(dt.day) +
         " " + TwoDigit(dt.hour) + ":" + TwoDigit(dt.minute);
}
