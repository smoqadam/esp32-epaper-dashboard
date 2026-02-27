#pragma once

#include <Arduino.h>

#include "DataModels.h"
#include "DisplayConfig.h"
#include "Icons.h"
#include "TimeUtils.h"

class DashboardRenderer {
 public:
  explicit DashboardRenderer(DisplayDriver& display);

  void Render(const WeatherInfo& weather, const NewsFeed& news);

 private:
  void DrawHeader(const UtcHeaderLabels& labels);
  void DrawWeatherBlock(const WeatherInfo& weather);
  void DrawQuoteBlock();
  void SetDefaultFont(uint8_t textSize);
  int16_t CenterTextXInBox(const String& text, int16_t xStart, int16_t xEnd);

  DisplayDriver& display_;
};
