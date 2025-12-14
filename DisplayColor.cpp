#include "DisplayColor.hpp"

DisplayColor::DisplayColor(Color bgColor, Color fgColor): bgColor(bgColor), fgColor(fgColor){
        Console::setColor(bgColor);
        Console::setColor(fgColor);
}