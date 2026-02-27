#include "DashboardRenderer.h"

#include <GxEPD2_BW.h>

namespace {
constexpr int16_t kBorderOffset = 1;
constexpr int16_t kLeftPanelWidth = 200;
constexpr int16_t kHorizontalDividerY = 150;
constexpr int16_t kHeaderDayBaseline = 40;
constexpr int16_t kHeaderDateBaseline = 65;
constexpr int16_t kHeaderTimeBaseline = 125;
constexpr int16_t kWeatherTempBaseline = 110;
constexpr int16_t kWeatherDescBaseline = 132;
constexpr int16_t kQuoteFirstLineY = 210;
constexpr int16_t kQuoteSecondLineY = 240;
constexpr const char* kQuoteText =
    "Be yourself; everyone else is already taken.";
constexpr const char* kQuoteAuthor = "- Oscar Wilde";
}

DashboardRenderer::DashboardRenderer(DisplayDriver& display)
    : display_(display) {}

void DashboardRenderer::Render(const WeatherInfo& weather,
                               const NewsFeed& news) {
  (void)news;
  const UtcHeaderLabels utcLabels = GetUtcHeaderLabels();
  display_.setFullWindow();
  display_.firstPage();
  do {
    display_.fillScreen(GxEPD_WHITE);
    display_.setTextColor(GxEPD_BLACK);
    const int16_t width = display_.width();
    const int16_t height = display_.height();
    const int16_t rightEdge = width - kBorderOffset - 1;
    display_.drawRect(kBorderOffset, kBorderOffset,
                      width - (kBorderOffset * 2),
                      height - (kBorderOffset * 2), GxEPD_BLACK);
    display_.drawLine(kLeftPanelWidth, kBorderOffset, kLeftPanelWidth,
                      kHorizontalDividerY, GxEPD_BLACK);
    display_.drawLine(kBorderOffset, kHorizontalDividerY, rightEdge,
                      kHorizontalDividerY, GxEPD_BLACK);
    DrawHeader(utcLabels);
    DrawWeatherBlock(weather);
    DrawQuoteBlock();
  } while (display_.nextPage());
}

void DashboardRenderer::DrawHeader(const UtcHeaderLabels& labels) {
  const int16_t leftX0 = kBorderOffset + 1;
  const int16_t leftX1 = kLeftPanelWidth - 1;

  SetDefaultFont(2);
  int16_t x = CenterTextXInBox(labels.dayLine, leftX0, leftX1);
  display_.setCursor(x, kHeaderDayBaseline);
  display_.print(labels.dayLine);

  SetDefaultFont(2);
  x = CenterTextXInBox(labels.dateLine, leftX0, leftX1);
  display_.setCursor(x, kHeaderDateBaseline);
  display_.print(labels.dateLine);

  SetDefaultFont(4);
  x = CenterTextXInBox(labels.timeLine, leftX0, leftX1);
  display_.setCursor(x, kHeaderTimeBaseline);
  display_.print(labels.timeLine);
}

void DashboardRenderer::DrawWeatherBlock(const WeatherInfo& weather) {
  const int16_t rightX0 = kLeftPanelWidth + 1;
  const int16_t rightX1 = display_.width() - kBorderOffset - 1;
  const int16_t panelWidth = rightX1 - rightX0;
  const IconAsset& icon = GetIconForCode(weather.conditionCode);

  int16_t iconX = rightX0 + (panelWidth - static_cast<int16_t>(icon.width)) / 2;
  if (iconX < rightX0) {
    iconX = rightX0;
  }
  const int16_t iconY = kBorderOffset + 10;
  display_.drawBitmap(iconX, iconY, icon.data, icon.width, icon.height,
                      GxEPD_BLACK);

  SetDefaultFont(3);
  String tempText = String(weather.temperatureC, 0) + "C";
  int16_t tempX = CenterTextXInBox(tempText, rightX0, rightX1);
  display_.setCursor(tempX, kWeatherTempBaseline);
  display_.print(tempText);

  SetDefaultFont(2);
  int16_t descX = CenterTextXInBox(weather.description, rightX0, rightX1);
  display_.setCursor(descX, kWeatherDescBaseline);
  display_.print(weather.description);
}

void DashboardRenderer::DrawQuoteBlock() {
  const int16_t quoteX0 = kBorderOffset + 1;
  const int16_t quoteX1 = display_.width() - kBorderOffset - 1;

  SetDefaultFont(2);
  int16_t textX = CenterTextXInBox(kQuoteText, quoteX0, quoteX1);
  display_.setCursor(textX, kQuoteFirstLineY);
  display_.print(kQuoteText);

  SetDefaultFont(2);
  textX = CenterTextXInBox(kQuoteAuthor, quoteX0, quoteX1);
  display_.setCursor(textX, kQuoteSecondLineY);
  display_.print(kQuoteAuthor);
}

void DashboardRenderer::SetDefaultFont(uint8_t textSize) {
  display_.setFont(nullptr);
  display_.setTextSize(textSize);
}

int16_t DashboardRenderer::CenterTextXInBox(const String& text, int16_t xStart,
                                            int16_t xEnd) {
  int16_t x1, y1;
  uint16_t w, h;
  display_.getTextBounds(text.c_str(), 0, 0, &x1, &y1, &w, &h);
  const int16_t boxWidth = xEnd - xStart;
  int16_t centered = xStart + (boxWidth - w) / 2;
  if (centered < xStart) {
    centered = xStart;
  }
  return centered;
}
