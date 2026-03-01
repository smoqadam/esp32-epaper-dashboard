#include "DateTimeWidget.h"

#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <GxEPD2_BW.h>

namespace
{
    constexpr int16_t kVerticalPadding = 4;
    constexpr int16_t kDayBaselineOffset = 32;
    constexpr int16_t kDateBaselineOffset = 62;
    constexpr int16_t kTimeBaselineOffset = 118;

    int16_t CenterText(const PanelBounds &bounds,
                       DisplayDriver &display,
                       const String &text)
    {
        int16_t x1, y1;
        uint16_t w, h;
        display.getTextBounds(text.c_str(), 0, 0, &x1, &y1, &w, &h);
        const int16_t usableWidth = bounds.width - (kVerticalPadding * 2);
        int16_t x = bounds.x + kVerticalPadding + (usableWidth - w) / 2;
        if (x < bounds.x + kVerticalPadding)
        {
            x = bounds.x + kVerticalPadding;
        }
        return x;
    }

    void RenderLabels(DisplayDriver &display,
                      const PanelBounds &bounds,
                      const DateTime &dateTime)
    {
        if (!dateTime.valid)
        {
            return;
        }

        const String dayLine = dateTime.DayName();
        const String dateLine = dateTime.DateString();
        const String timeLine = dateTime.TimeString();

        display.setTextColor(GxEPD_BLACK);

        display.setFont(&FreeSansBold12pt7b);
        int16_t x = CenterText(bounds, display, dayLine);
        display.setCursor(x, bounds.y + kDayBaselineOffset);
        display.print(dayLine);

        display.setFont(&FreeSans12pt7b);
        x = CenterText(bounds, display, dateLine);
        display.setCursor(x, bounds.y + kDateBaselineOffset);
        display.print(dateLine);

        display.setFont(&FreeSansBold24pt7b);
        x = CenterText(bounds, display, timeLine);
        display.setCursor(x, bounds.y + kTimeBaselineOffset);
        display.print(timeLine);
    }
} // namespace

DateTimeWidget::DateTimeWidget(const PanelBounds &bounds)
    : panelBounds(bounds) {}

void DateTimeWidget::SetDateTime(const DateTime& dt)
{
    dateTime = dt;
}

void DateTimeWidget::Draw(DisplayDriver &display)
{
    RenderLabels(display, panelBounds, dateTime);
}

void DateTimeWidget::Update(DisplayDriver &display)
{
    display.setPartialWindow(panelBounds.x, panelBounds.y,
                             panelBounds.width, panelBounds.height);
    display.firstPage();
    do
    {
        // Clear inside the panel before repainting
        PanelBounds inner = panelBounds.inset(1, 1);
        display.fillRect(inner.x, inner.y, inner.width, inner.height, GxEPD_WHITE);

        RenderLabels(display, panelBounds, dateTime);
    } while (display.nextPage());
    display.setFullWindow();
}
