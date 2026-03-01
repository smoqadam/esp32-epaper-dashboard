#pragma once

#include "../config/DisplayConfig.h"

class Widget {
    public:
     virtual ~Widget() = default;
     virtual void Draw(DisplayDriver& display) = 0;
     virtual void Update(DisplayDriver& display) { Draw(display); }
};
