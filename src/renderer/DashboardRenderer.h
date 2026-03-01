#pragma once

#include <Arduino.h>

#include "../config/DisplayConfig.h"
#include "../data/DataModels.h"
#include "../data/DateTime.h"
#include "../widgets/DateTimeWidget.h"
#include "../widgets/PanelBounds.h"
#include "../widgets/QuoteWidget.h"
#include "../widgets/WeatherWidget.h"

class DashboardRenderer {
 public:
  explicit DashboardRenderer(DisplayDriver& display);

  void Render(const DateTime& dateTime, const WeatherInfo& weather,
              const Quote& quote);
  void UpdateDateTime(const DateTime& dateTime);
  void UpdateQuote(const Quote& quote);

 private:
  void DrawFrame();

  DisplayDriver& display_;
  DateTimeWidget dateTimeWidget_;
  WeatherWidget weatherWidget_;
  QuoteWidget quoteWidget_;
};
