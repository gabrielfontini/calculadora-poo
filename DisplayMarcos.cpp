#include "DisplayMarcos.hpp"
#include <iostream>

void DisplayMarcos::addDigit(Digit digit) {
    switch(digit){
        case ZERO:  std::cout << "0"; break;
        case ONE:   std::cout << "1"; break;
        case TWO:   std::cout << "2"; break;
        case THREE: std::cout << "3"; break;
        case FOUR:  std::cout << "4"; break;
        case FIVE:  std::cout << "5"; break;
        case SIX:   std::cout << "6"; break;
        case SEVEN: std::cout << "7"; break;
        case EIGHT: std::cout << "8"; break;
        case NINE:  std::cout << "9"; break;
        default: break;
    }
}

void DisplayMarcos::clear() {
    std::cout << std::endl;
}

void DisplayMarcos::setDecimalSeparator() {
    std::cout << ".";
}

void DisplayMarcos::setError() {
    std::cout << "e";   
}

void DisplayMarcos::setSignal(Signal signal) {
    std::cout << (signal == NEGATIVE? "-":"");
}

void DisplayMarcos::setMemory() {
    std::cout << "m";
}