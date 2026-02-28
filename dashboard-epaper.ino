#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <WiFi.h>

#include "DashboardRenderer.h"
#include "DisplayConfig.h"
#include "DummyData.h"
#include "QuoteFetcher.h"
#include "TimeUtils.h"

DisplayDriver display(GxEPD2_420_GDEY042T81(DisplayPins::kCS, DisplayPins::kDC,
                                            DisplayPins::kRST, DisplayPins::kBUSY));

DashboardRenderer renderer(display);
WeatherInfo currentWeather;
NewsFeed currentNews;
Quote currentQuote;
QuoteFetcher quoteFetcher;

namespace {
const char* kWifiSsid = "WIFI_SSID";
const char* kWifiPassword = "WIFI_PASS";
constexpr uint8_t kWifiMaxAttempts = 40;
constexpr uint32_t kWifiRetryDelayMs = 500;
} 

bool EnsureWifiConnected() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(kWifiSsid, kWifiPassword);
  Serial.printf("[WiFi] Connecting to %s", kWifiSsid);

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

void setup() {
  Serial.begin(115200);
  // Keep the panel in its default (landscape) orientation and use the
  // initialization pattern known to work on this hardware.
  display.init(115200, true, 2, false);
  ConfigureUtcClock();
  const bool wifiReady = EnsureWifiConnected();

  currentWeather = DummyData::GetWeather();
  currentNews = DummyData::GetNews();
  currentQuote = DummyData::GetQuote();

  Quote fetchedQuote;
  if (wifiReady && quoteFetcher.FetchQuote(fetchedQuote)) {
    currentQuote = fetchedQuote;
  } else {
    Serial.println("[Main] Quote fetch skipped or failed, using default quote");
  }

  renderer.Render(currentWeather, currentNews, currentQuote);
}

void loop() {
  delay(15 * 60 * 1000UL);
}
