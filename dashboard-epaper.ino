#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <WiFi.h>

#include "config/DisplayConfig.h"
#include "renderer/DashboardRenderer.h"
#include "data/QuoteFetcher.h"
#include "data/DateTime.h"
#include "data/DataModels.h"
#include "config/secrets.h"

DisplayDriver display(GxEPD2_420_GDEY042T81(DisplayPins::kCS, DisplayPins::kDC,
                                            DisplayPins::kRST, DisplayPins::kBUSY));

DashboardRenderer renderer(display);
WeatherInfo currentWeather{};
Quote currentQuote{};
DateTime currentDateTime{};
QuoteFetcher quoteFetcher;
bool dateTimeInitialized = false;
bool dashboardRendered = false;
unsigned long lastDateTimePollMs = 0;

namespace {
constexpr uint8_t kWifiMaxAttempts = 40;
constexpr uint32_t kWifiRetryDelayMs = 500;
}  // namespace

bool EnsureWifiConnected() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(Secrets::kWifiSsid, Secrets::kWifiPassword);
  Serial.printf("[WiFi] Connecting to %s", Secrets::kWifiSsid);

  uint8_t attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < kWifiMaxAttempts) {
    delay(kWifiRetryDelayMs);
    Serial.print('.');
    ++attempts;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[WiFi] Connected, IP: %s\n", WiFi.localIP().toString().c_str());
    return true;
  }

  Serial.println("[WiFi] Connection failed");
  return false;
}

void SyncDateTime() {
  DateTime latest = GetLocalDateTime();
  if (!latest.valid) {
    return;
  }

  const bool changed =
      !dateTimeInitialized ||
      latest.weekday != currentDateTime.weekday ||
      latest.day != currentDateTime.day ||
      latest.month != currentDateTime.month ||
      latest.year != currentDateTime.year ||
      latest.hour != currentDateTime.hour ||
      latest.minute != currentDateTime.minute ||
      latest.isDst != currentDateTime.isDst;
  if (!changed) {
    return;
  }

  currentDateTime = latest;
  dateTimeInitialized = true;
  if (dashboardRendered) {
    renderer.UpdateDateTime(currentDateTime);
  }
}

void setup() {
  Serial.begin(115200);
  display.init(115200, true, 2, false);
  const bool wifiReady = EnsureWifiConnected();
  ConfigureLocalClock();
  SyncDateTime();

  Quote fetchedQuote;
  if (wifiReady && quoteFetcher.FetchQuote(fetchedQuote)) {
    currentQuote = fetchedQuote;
  } else {
    Serial.println("[Main] Quote fetch skipped or failed; quote section will be blank");
  }

  renderer.Render(currentDateTime, currentWeather, currentQuote);
  dashboardRendered = true;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastDateTimePollMs >= 1000) {
    lastDateTimePollMs = now;
    SyncDateTime();
  }
  delay(50);
}
