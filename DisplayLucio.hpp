#pragma once
#include "core/console.hpp"
#include "core/Calculator.hpp"

#include <iostream>

class DisplayLucio: public Display
{
    const char * symbols[10][5] = {
    {"████", "█  █", "█  █", "█  █", "████"},
    {"   █", "   █", "   █", "   █", "   █"},
    {"████", "   █", "████", "█   ", "████"},
    {"████", "   █", " ███", "   █", "████"},
    {"█  █", "█  █", "████", "   █", "   █"},
    {"████", "█   ", "████", "   █", "████"},
    {"████", "█   ", "████", "█  █", "████"},
    {"████", "   █", "   █", "   █", "   █"},
    {"████", "█  █", "████", "█  █", "████"},
    {"████", "█  █", "████", "   █", "████"}};

    Digit digits[Display::MAX_DIGITS];
    unsigned char digitsCount = 0;
    unsigned char decimalSeparatorPosition = 0;

    bool error = false;
    bool memory = false;
    bool negative = false;

protected:
    void refresh();
    void refreshControls(int row, int col);
    void showDigit(int digitIndex, int row, int col);

public:
    void addDigit(Digit digit);
    void setDecimalSeparator();

    void clear();

    void setMemory();
    void setSignal(Signal);
    void setError();
};
