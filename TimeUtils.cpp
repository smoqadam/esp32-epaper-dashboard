#include "TimeUtils.h"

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

void ConfigureLocalClock() {
#if defined(ESP32)
  configTzTime(kBerlinTimezone, "pool.ntp.org", "time.nist.gov",
               "time.google.com");
#endif
}

String FormatLocalNow() {
  struct tm timeinfo;
  if (!FetchLocalTm(&timeinfo)) {
    return String("Time unavailable");
  }

  const char* tz_abbrev = timeinfo.tm_isdst ? "CEST" : "CET";
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d %s",
           timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday,
           timeinfo.tm_hour, timeinfo.tm_min, tz_abbrev);
  return String(buffer);
}

DateTimeLabels GetDateTimeLabels() {
  DateTimeLabels labels;
  struct tm timeinfo;
  if (!FetchLocalTm(&timeinfo)) {
    labels.valid = false;
    labels.dayLine = "TIME NOT SET";
    labels.dateLine = "CONNECT WIFI FOR NTP";
    labels.timeLine = "--:--";
    return labels;
  }

  labels.valid = true;
  const char* day_name = kDayNames[timeinfo.tm_wday % 7];
  const char* month = kMonthAbbrev[timeinfo.tm_mon % 12];

  labels.dayLine = String(day_name);
  labels.dateLine = String(timeinfo.tm_mday) + " " + month + " " +
                    String(timeinfo.tm_year + 1900);
  labels.timeLine = TwoDigit(timeinfo.tm_hour) + ":" + TwoDigit(timeinfo.tm_min);
  return labels;
}
