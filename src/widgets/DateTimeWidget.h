#pragma once

#include "PanelBounds.h"
#include "../data/DateTime.h"
#include "Widget.h"

class DateTimeWidget : public Widget
{
public:
    DateTimeWidget(const PanelBounds& bounds);
    void Draw(DisplayDriver &display) override;
    void Update(DisplayDriver &display) override;
    void SetDateTime(const DateTime& dateTime);

private:
    DateTime dateTime{};
    PanelBounds panelBounds;
};
