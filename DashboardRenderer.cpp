#include "DashboardRenderer.h"

#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <GxEPD2_BW.h>

namespace {
constexpr int16_t kBorderOffset = 1;
constexpr int16_t kLeftPanelWidth = 200;
constexpr int16_t kHorizontalDividerY = 150;
constexpr int16_t kDateTimeDayBaseline = 40;
constexpr int16_t kDateTimeDateBaseline = 70;
constexpr int16_t kDateTimeTimeBaseline = 125;
constexpr int16_t kWeatherTempBaseline = 110;
constexpr int16_t kWeatherDescBaseline = 132;
constexpr int16_t kQuoteFirstLineY = 210;
constexpr int16_t kQuoteSidePadding = 18;
}

DashboardRenderer::DashboardRenderer(DisplayDriver& display)
    : display_(display) {}

void DashboardRenderer::Render(const DateTimeLabels& dateTime,
                               const WeatherInfo& weather,
                               const Quote& quote) {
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
    if (dateTime.valid) {
      DrawDateTime(dateTime);
    }
    DrawWeatherBlock(weather);
    DrawQuoteBlock(quote);
  } while (display_.nextPage());
}

void DashboardRenderer::UpdateDateTime(const DateTimeLabels& labels) {
  const int16_t windowX = kBorderOffset;
  const int16_t windowY = kBorderOffset;
  const int16_t windowW = kLeftPanelWidth - kBorderOffset;
  const int16_t windowH = kHorizontalDividerY - kBorderOffset;

  display_.setPartialWindow(windowX, windowY, windowW, windowH);
  display_.firstPage();
  do {
    display_.fillRect(kBorderOffset + 1, kBorderOffset + 1,
                      kLeftPanelWidth - (kBorderOffset + 2),
                      kHorizontalDividerY - (kBorderOffset + 2), GxEPD_WHITE);
    display_.setTextColor(GxEPD_BLACK);
    DrawDateTime(labels);
  } while (display_.nextPage());
  display_.setFullWindow();
}

void DashboardRenderer::UpdateQuote(const Quote& quote) {
  const int16_t fullWidth = display_.width() - (kBorderOffset * 2);
  const int16_t height = display_.height() - kHorizontalDividerY - kBorderOffset;
  display_.setPartialWindow(kBorderOffset, kHorizontalDividerY, fullWidth,
                            height);
  display_.firstPage();
  do {
    display_.fillRect(kBorderOffset + 1, kHorizontalDividerY + 1,
                      fullWidth - 2, height - 2, GxEPD_WHITE);
    display_.setTextColor(GxEPD_BLACK);
    DrawQuoteBlock(quote);
  } while (display_.nextPage());
  display_.setFullWindow();
}

void DashboardRenderer::DrawDateTime(const DateTimeLabels& labels) {
  const int16_t leftX0 = kBorderOffset + 1;
  const int16_t leftX1 = kLeftPanelWidth - 1;

  display_.setFont(&FreeSansBold12pt7b);
  int16_t x = CenterTextXInBox(labels.dayLine, leftX0, leftX1);
  display_.setCursor(x, kDateTimeDayBaseline);
  display_.print(labels.dayLine);

  display_.setFont(&FreeSans12pt7b);
  x = CenterTextXInBox(labels.dateLine, leftX0, leftX1);
  display_.setCursor(x, kDateTimeDateBaseline);
  display_.print(labels.dateLine);

  display_.setFont(&FreeSansBold24pt7b);
  x = CenterTextXInBox(labels.timeLine, leftX0, leftX1);
  display_.setCursor(x, kDateTimeTimeBaseline);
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
                      GxEPD_WHITE, GxEPD_BLACK);

  display_.setFont(&FreeSans12pt7b);
  String tempText = String(weather.temperatureC, 0) + "c";
  int16_t tempX = CenterTextXInBox(tempText, rightX0, rightX1);
  display_.setCursor(tempX, kWeatherTempBaseline);
  display_.print(tempText);

  display_.setFont(&FreeSansBold12pt7b);
  int16_t descX = CenterTextXInBox(weather.description, rightX0, rightX1);
  display_.setCursor(descX, kWeatherDescBaseline);
  display_.print(weather.description);
}


void DashboardRenderer::DrawQuoteBlock(const Quote& quote) {
  const int16_t quoteX0 = kBorderOffset + kQuoteSidePadding;
  const int16_t quoteX1 = display_.width() - kBorderOffset - kQuoteSidePadding;
  const int16_t lineHeight = 28; // adjust to match FreeSans12pt7b line height

  display_.setFont(&FreeSans12pt7b);

  // Draw wrapped + centered quote text, returns the Y after last line
  if (quote.text.isEmpty()) {
    return;
  }
  int16_t nextY = DrawWrappedCentered(quote.text.c_str(), quoteX0, quoteX1,
                                      kQuoteFirstLineY, lineHeight);

  // Draw author line below the quote with a small gap
  nextY += 8; // gap between quote and author
  if (quote.author.isEmpty()) {
    return;
  }
  String authorLine = "- " + quote.author;
  int16_t textX = CenterTextXInBox(authorLine, quoteX0, quoteX1);
  display_.setCursor(textX, nextY);
  display_.print(authorLine);
}

int16_t DashboardRenderer::DrawWrappedCentered(const char* text, int16_t x0, int16_t x1, int16_t startY, int16_t lineHeight) {
  const int16_t maxWidth = x1 - x0;
  char word[64];
  char line[256] = "";
  int16_t lineY = startY;
  const char* ptr = text;

  while (*ptr) {
    // Extract next word
    int i = 0;
    while (*ptr && *ptr != ' ') word[i++] = *ptr++;
    word[i] = '\0';
    if (*ptr == ' ') ptr++;

    // Test if word fits on current line
    char test[256];
    snprintf(test, sizeof(test), "%s%s%s", line, (line[0] ? " " : ""), word);

    int16_t x1b, y1;
    uint16_t w, h;
    display_.getTextBounds(test, x0, lineY, &x1b, &y1, &w, &h);

    if (w > maxWidth && line[0] != '\0') {
      // Draw current line centered, then start a new one
      int16_t textX = x0 + (maxWidth - w) / 2;

      // Remeasure just the current line (not test) for accurate centering
      display_.getTextBounds(line, x0, lineY, &x1b, &y1, &w, &h);
      textX = x0 + (maxWidth - w) / 2;

      display_.setCursor(textX, lineY);
      display_.print(line);
      lineY += lineHeight;
      strcpy(line, word);
    } else {
      strcpy(line, test);
    }
  }

  // Draw the last remaining line centered
  if (line[0]) {
    int16_t x1b, y1;
    uint16_t w, h;
    display_.getTextBounds(line, x0, lineY, &x1b, &y1, &w, &h);
    int16_t textX = x0 + (maxWidth - w) / 2;
    display_.setCursor(textX, lineY);
    display_.print(line);
    lineY += lineHeight;
  }

  return lineY;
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
