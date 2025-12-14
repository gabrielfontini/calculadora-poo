#include "mydisplaymatheus.hpp"
#include "core/console.hpp"
#include <iostream>

void DisplayMatheus::refresh() {
    Console::clearScreen();
    for (int i = 0; i < this->digitsCount; i++) {
        this->showDigit(this->digits[i], 1, i + 1);
    }
    this->refreshControls(1, 0);
    Console::setCursor(6,1); 
}

void DisplayMatheus::refreshControls(int row, int col) {
    if(this->memory){
        Console::setCursor(row, col * 6);
        std::cout << "▐▚▞▌";
    }
    if(this->negative){
        Console::setCursor(row + 1, col * 6);
        std::cout << "▂▂▂▂";
    }
    if(this->error){
        Console::setCursor(row + 2, col * 6);
        std::cout << "╔══";
        Console::setCursor(row + 3, col * 6);
        std::cout << "╠══";
        Console::setCursor(row + 4, col * 6);
        std::cout << "╚══";
    }
}

void DisplayMatheus::showDigit(int digitIndex, int row, int col) {
    for (int i = 0; i < 5; i++) {
        Console::setCursor(row + i, col * 6);
        std::cout << symbols[digitIndex][i];
    }
    if (this->decimalSeparatorPosition == col) {
        std::cout << "▗";
    }
}

void DisplayMatheus::addDigit(Digit digit) {   
    if(this->digitsCount >= MAX_DIGITS) return;
    this->digits[this->digitsCount++] = digit;
    this->refresh();
}

void DisplayMatheus::setDecimalSeparator() {
    if (this->decimalSeparatorPosition == 0){
        this->decimalSeparatorPosition = this->digitsCount;
        this->refresh();
    }
}        

void DisplayMatheus::clear() {
    this->digitsCount = 0;
    this->decimalSeparatorPosition = 0;
    this->memory = false;
    this->negative = false;
    this->error = false;
    this->refresh();
}    

void DisplayMatheus::setMemory() {
    this->memory = true;
    this->refresh();
}

void DisplayMatheus::setSignal(Signal signal) {
    this->negative = NEGATIVE == signal;
    this->refresh();
}

void DisplayMatheus::setError() {
    this->error = true;
    this->refresh();
}