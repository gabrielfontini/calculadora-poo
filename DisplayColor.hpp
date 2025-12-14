#pragma once
#include "DisplayLucio.hpp"

class DisplayColor : public DisplayLucio
{
private:
    Color bgColor;
    Color fgColor;
public:
    DisplayColor(Color bgColor, Color fgColor);
};