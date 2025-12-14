#pragma once
#include "core/Calculator.hpp"
#include "core/console.hpp"
#include <vector>
class DisplayLucas:public Display{
private:
    std::vector<char> buffer;
    bool erro=false,negativo=false,memoria=false,temDecimal=false;
    void refresh();
public:
    DisplayLucas();
    void addDigit(Digit)override; void setDecimalSeparator()override; void clear()override;
    void setMemory()override; void setSignal(Signal)override; void setError()override;
};
