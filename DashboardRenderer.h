#pragma once

#include <Arduino.h>

#include "DataModels.h"
#include "DisplayConfig.h"
#include "Icons.h"
#include "TimeUtils.h"

class DashboardRenderer {
 public:
  explicit DashboardRenderer(DisplayDriver& display);

  void Render(const WeatherInfo& weather, const NewsFeed& news,
              const Quote& quote);

 private:
  void DrawHeader(const UtcHeaderLabels& labels);
  void DrawWeatherBlock(const WeatherInfo& weather);
  void DrawQuoteBlock(const Quote& quote);
  int16_t CenterTextXInBox(const String& text, int16_t xStart, int16_t xEnd);
  int16_t DrawWrappedCentered(const char* text, int16_t x0, int16_t x1,
                              int16_t startY, int16_t lineHeight);
  DisplayDriver& display_;
};
