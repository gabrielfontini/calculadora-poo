#pragma once


#include "core/Calculator.hpp"



class DisplayMatheus: public Display{
    const char * symbols[10][5] = {
    {"████", "█  █", "█  █", "█  █", "████"}, // 0
    {"   █", "   █", "   █", "   █", "   █"}, // 1
    {"████", "   █", "████", "█   ", "████"}, // 2
    {"████", "   █", " ███", "   █", "████"}, // 3
    {"█  █", "█  █", "████", "   █", "   █"}, // 4
    {"████", "█   ", "████", "   █", "████"}, // 5
    {"████", "█   ", "████", "█  █", "████"}, // 6
    {"████", "   █", "   █", "   █", "   █"}, // 7
    {"████", "█  █", "████", "█  █", "████"}, // 8
    {"████", "█  █", "████", "   █", "████"}}; // 9


    static const unsigned char MAX_DIGITS = 8; // maximo de 8 digitos 
    Digit digits[MAX_DIGITS];
    unsigned char digitsCount = 0;
    unsigned char decimalSeparatorPosition = 0;

    /// Indica se o display deve mostrar o indicador de erro, memoria ou negativo
    bool error = false;
    bool memory = false;
    bool negative = false;

    /// Atualiza o display
    void refresh();
   
    
    void refreshControls(int row, int col);
    

    ///  Mostra um dígito no display
    ///  digitIndex Índice do dígito a ser mostrado
    ///  row Linha onde o dígito será mostrado
    ///  col Coluna onde o dígito será mostrado
    void showDigit(int digitIndex, int row, int col);
    

public:
    void addDigit(Digit digit);
     

    void setDecimalSeparator();

    void clear();
    

    void setMemory();
   

    void setSignal(Signal);
   

    void setError();
   
};

 