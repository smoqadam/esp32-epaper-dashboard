#include <Arduino.h>
#include <GxEPD2_BW.h>

#include "DashboardRenderer.h"
#include "DisplayConfig.h"
#include "DummyData.h"
#include "TimeUtils.h"

DisplayDriver display(GxEPD2_420_GDEY042T81(DisplayPins::kCS, DisplayPins::kDC,
                                            DisplayPins::kRST, DisplayPins::kBUSY));

DashboardRenderer renderer(display);
WeatherInfo currentWeather;
NewsFeed currentNews;

void setup() {
  Serial.begin(115200);
  // Keep the panel in its default (landscape) orientation and use the
  // initialization pattern known to work on this hardware.
  display.init(115200, true, 2, false);
  ConfigureUtcClock();

  currentWeather = DummyData::GetWeather();
  currentNews = DummyData::GetNews();

  renderer.Render(currentWeather, currentNews);
}

void loop() {
  delay(15 * 60 * 1000UL);
}
