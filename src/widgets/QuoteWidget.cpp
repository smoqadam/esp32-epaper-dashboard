#include "QuoteWidget.h"

#include <Fonts/FreeSans12pt7b.h>
#include <GxEPD2_BW.h>

namespace {
constexpr int16_t kLineHeight = 28;
constexpr int16_t kQuoteTopPadding = 60;
constexpr int16_t kQuoteSidePadding = 18;
constexpr int16_t kQuoteAuthorGap = 8;
}

QuoteWidget::QuoteWidget(const PanelBounds& bounds) : bounds_(bounds) {}

void QuoteWidget::SetQuote(const Quote& quote) {
  quote_ = quote;
}

void QuoteWidget::Draw(DisplayDriver& display) {
  DrawContent(display);
}

void QuoteWidget::Update(DisplayDriver& display) {
  display.setPartialWindow(bounds_.x, bounds_.y, bounds_.width, bounds_.height);
  display.firstPage();
  do {
    display.fillRect(bounds_.x, bounds_.y, bounds_.width, bounds_.height,
                     GxEPD_WHITE);
    DrawContent(display);
  } while (display.nextPage());
  display.setFullWindow();
}

void QuoteWidget::DrawContent(DisplayDriver& display) {
  display.setFont(&FreeSans12pt7b);
  if (quote_.text.isEmpty()) {
    return;
  }
  const int16_t quoteX0 = bounds_.x + kQuoteSidePadding;
  const int16_t quoteX1 = bounds_.x + bounds_.width - kQuoteSidePadding;
  int16_t nextY =
      DrawWrapped(display, quote_.text.c_str(), quoteX0, quoteX1,
                  bounds_.y + kQuoteTopPadding, kLineHeight);
  nextY += kQuoteAuthorGap;
  if (quote_.author.isEmpty()) {
    return;
  }
  String authorLine = "- " + quote_.author;
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(authorLine.c_str(), 0, 0, &x1, &y1, &w, &h);
  int16_t textX = quoteX0 + ((quoteX1 - quoteX0) - static_cast<int16_t>(w)) / 2;
  if (textX < quoteX0) {
    textX = quoteX0;
  }
  display.setCursor(textX, nextY);
  display.print(authorLine);
}

int16_t QuoteWidget::DrawWrapped(DisplayDriver& display, const char* text,
                                 int16_t x0, int16_t x1, int16_t startY,
                                 int16_t lineHeight) {
  const int16_t maxWidth = x1 - x0;
  char word[64];
  char line[256] = "";
  int16_t lineY = startY;
  const char* ptr = text;

  while (*ptr) {
    int i = 0;
    while (*ptr && *ptr != ' ') word[i++] = *ptr++;
    word[i] = '\0';
    if (*ptr == ' ') ptr++;

    char test[256];
    snprintf(test, sizeof(test), "%s%s%s", line, (line[0] ? " " : ""), word);

    int16_t x1b, y1;
    uint16_t w, h;
    display.getTextBounds(test, x0, lineY, &x1b, &y1, &w, &h);

    if (w > maxWidth && line[0] != '\0') {
      int16_t textX = x0 + (maxWidth - static_cast<int16_t>(w)) / 2;
      display.getTextBounds(line, x0, lineY, &x1b, &y1, &w, &h);
      textX = x0 + (maxWidth - static_cast<int16_t>(w)) / 2;
      display.setCursor(textX, lineY);
      display.print(line);
      lineY += lineHeight;
      strcpy(line, word);
    } else {
      strcpy(line, test);
    }
  }

  if (line[0]) {
    int16_t x1b, y1;
    uint16_t w, h;
    display.getTextBounds(line, x0, lineY, &x1b, &y1, &w, &h);
    int16_t textX = x0 + (maxWidth - static_cast<int16_t>(w)) / 2;
    display.setCursor(textX, lineY);
    display.print(line);
    lineY += lineHeight;
  }

  return lineY;
}
