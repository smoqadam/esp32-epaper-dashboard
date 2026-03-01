#include "WeatherWidget.h"

#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <GxEPD2_BW.h>

#include "../assets/Icons.h"

namespace {
constexpr int16_t kWeatherTempBaseline = 110;
constexpr int16_t kWeatherDescBaseline = 132;
constexpr int16_t kIconTopOffset = 10;
}

WeatherWidget::WeatherWidget(const PanelBounds& bounds) : bounds_(bounds) {}

void WeatherWidget::SetWeather(const WeatherInfo& weather) {
  weather_ = weather;
}

void WeatherWidget::Draw(DisplayDriver& display) {
  DrawContent(display);
}

void WeatherWidget::Update(DisplayDriver& display) {
  display.setPartialWindow(bounds_.x, bounds_.y, bounds_.width, bounds_.height);
  display.firstPage();
  do {
    display.fillRect(bounds_.x, bounds_.y, bounds_.width, bounds_.height,
                     GxEPD_WHITE);
    DrawContent(display);
  } while (display.nextPage());
  display.setFullWindow();
}

void WeatherWidget::DrawContent(DisplayDriver& display) {
  PanelBounds inner = bounds_.inset(1, 1);
  const int16_t rightX0 = inner.x;
  const int16_t rightX1 = inner.x + inner.width - 1;
  const int16_t panelWidth = inner.width;
  const IconAsset& icon = GetIconForCode(weather_.conditionCode);

  int16_t iconX =
      rightX0 + (panelWidth - static_cast<int16_t>(icon.width)) / 2;
  if (iconX < rightX0) {
    iconX = rightX0;
  }
  const int16_t iconY = inner.y + kIconTopOffset;
  display.drawBitmap(iconX, iconY, icon.data, icon.width, icon.height,
                     GxEPD_WHITE, GxEPD_BLACK);

  auto centerX = [&](const String& text) {
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(text.c_str(), 0, 0, &x1, &y1, &w, &h);
    int16_t x = rightX0 + (inner.width - static_cast<int16_t>(w)) / 2;
    if (x < rightX0) {
      x = rightX0;
    }
    return x;
  };

  display.setFont(&FreeSans12pt7b);
  String tempText = String(weather_.temperatureC, 0) + "c";
  int16_t tempX = centerX(tempText);
  display.setCursor(tempX, bounds_.y + kWeatherTempBaseline);
  display.print(tempText);

  display.setFont(&FreeSansBold12pt7b);
  int16_t descX = centerX(weather_.description);
  display.setCursor(descX, bounds_.y + kWeatherDescBaseline);
  display.print(weather_.description);
}
