#include "DashboardRenderer.h"

#include <GxEPD2_BW.h>

namespace {
constexpr int16_t kBorderOffset = 1;
constexpr int16_t kLeftPanelWidth = 200;
constexpr int16_t kHorizontalDividerY = 150;

PanelBounds MakeDateTimeBounds() {
  return {static_cast<int16_t>(kBorderOffset),
          static_cast<int16_t>(kBorderOffset),
          static_cast<int16_t>(kLeftPanelWidth - kBorderOffset),
          static_cast<int16_t>(kHorizontalDividerY - kBorderOffset)};
}

PanelBounds MakeWeatherBounds(const DisplayDriver& display) {
  const int16_t width = display.width();
  return {static_cast<int16_t>(kLeftPanelWidth + 1),
          static_cast<int16_t>(kBorderOffset),
          static_cast<int16_t>(width - kLeftPanelWidth - kBorderOffset - 1),
          static_cast<int16_t>(kHorizontalDividerY - kBorderOffset)};
}

PanelBounds MakeQuoteBounds(const DisplayDriver& display) {
  const int16_t width = display.width();
  const int16_t height = display.height();
  return {static_cast<int16_t>(kBorderOffset),
          static_cast<int16_t>(kHorizontalDividerY),
          static_cast<int16_t>(width - (kBorderOffset * 2)),
          static_cast<int16_t>(height - kHorizontalDividerY - kBorderOffset)};
}
}  // namespace

DashboardRenderer::DashboardRenderer(DisplayDriver& display)
    : display_(display),
      dateTimeWidget_(MakeDateTimeBounds()),
      weatherWidget_(MakeWeatherBounds(display)),
      quoteWidget_(MakeQuoteBounds(display)) {}

void DashboardRenderer::Render(const DateTime& dateTime,
                               const WeatherInfo& weather,
                               const Quote& quote) {
  dateTimeWidget_.SetDateTime(dateTime);
  weatherWidget_.SetWeather(weather);
  quoteWidget_.SetQuote(quote);

  display_.setFullWindow();
  display_.firstPage();
  do {
    display_.fillScreen(GxEPD_WHITE);
    DrawFrame();
    dateTimeWidget_.Draw(display_);
    weatherWidget_.Draw(display_);
    quoteWidget_.Draw(display_);
  } while (display_.nextPage());
}

void DashboardRenderer::UpdateDateTime(const DateTime& dateTime) {
  dateTimeWidget_.SetDateTime(dateTime);
  dateTimeWidget_.Update(display_);
}

void DashboardRenderer::UpdateQuote(const Quote& quote) {
  quoteWidget_.SetQuote(quote);
  quoteWidget_.Update(display_);
}

void DashboardRenderer::DrawFrame() {
  const int16_t width = display_.width();
  const int16_t height = display_.height();
  const int16_t rightEdge = width - kBorderOffset - 1;

  display_.setTextColor(GxEPD_BLACK);
  display_.drawRect(kBorderOffset, kBorderOffset,
                    width - (kBorderOffset * 2),
                    height - (kBorderOffset * 2), GxEPD_BLACK);
  display_.drawLine(kLeftPanelWidth, kBorderOffset, kLeftPanelWidth,
                    kHorizontalDividerY, GxEPD_BLACK);
  display_.drawLine(kBorderOffset, kHorizontalDividerY, rightEdge,
                    kHorizontalDividerY, GxEPD_BLACK);
}
