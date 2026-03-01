#pragma once

#include "../data/DataModels.h"
#include "PanelBounds.h"
#include "Widget.h"

class QuoteWidget : public Widget {
 public:
  explicit QuoteWidget(const PanelBounds& bounds);
  void SetQuote(const Quote& quote);
  void Draw(DisplayDriver& display) override;
  void Update(DisplayDriver& display) override;

 private:
  void DrawContent(DisplayDriver& display);
  int16_t DrawWrapped(DisplayDriver& display, const char* text, int16_t x0,
                      int16_t x1, int16_t startY, int16_t lineHeight);

  PanelBounds bounds_;
  Quote quote_{};
};
