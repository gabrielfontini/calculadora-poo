#pragma once // Garanto que esse arquivo so entra uma vez na compilacao
#include "core/Calculator.hpp" 
#include "KeyBaseFon.hpp" 

// Defino a classe da tecla numerica, herdando da minha base e da interface de digito do core
class KeyDigitFon: public KeyBaseFon, public KeyDigit {
    Digit digit; // Variavel pra guardar qual numero essa tecla representa (tipo 0, 5, 9)

public:
    // Construtor que recebe o digito especifico e o simbolo (texto) da tecla
    KeyDigitFon(Digit, Symbol);
    
    void press() override; // Metodo que define o que acontece quando eu aperto essa tecla
    Digit getDigit() override; // Metodo que devolve qual numero eu sou

    // Essas linhas resolvem a ambiguidade da heranca multipla, forçando usar o que ja fiz na KeyBaseFon
    void setKeyboard(Keyboard* keyboard) override { KeyBaseFon::setKeyboard(keyboard); }
    Keyboard* getKeyboard() override { return KeyBaseFon::getKeyboard(); }
    Symbol getSymbol() override { return KeyBaseFon::getSymbol(); }
};