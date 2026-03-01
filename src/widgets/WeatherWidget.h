#pragma once

#include "PanelBounds.h"
#include "Widget.h"
#include "../data/DataModels.h"

class WeatherWidget : public Widget {
 public:
  explicit WeatherWidget(const PanelBounds& bounds);
  void SetWeather(const WeatherInfo& weather);
  void Draw(DisplayDriver& display) override;
  void Update(DisplayDriver& display) override;

 private:
  void DrawContent(DisplayDriver& display);

  PanelBounds bounds_;
  WeatherInfo weather_{};
};
