#pragma once
#include "core/Calculator.hpp" // Inclui as definições corretas (Digit, Display, etc.)

class DisplayMarcos : public Display {
public:
    void addDigit(Digit digit) override;
    void setDecimalSeparator() override;
    void clear() override;
    void setMemory() override;
    void setSignal(Signal) override;
    void setError() override;
};