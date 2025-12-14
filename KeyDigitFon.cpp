#include "KeyDigitFon.hpp" 

// Construtor: chamo a classe pai (KeyBaseFon) pra guardar o simbolo (texto) e guardo qual numero (digito) eu sou aqui
KeyDigitFon::KeyDigitFon(Digit digit, Symbol symbol): KeyBaseFon(symbol), digit(digit) {}

// Metodo que roda quando eu aperto essa tecla numerica
void KeyDigitFon::press(){
    // Confiro se essa tecla ta ligada num teclado de verdade
    if(this->keyboard){
        // Se tiver teclado, pego a CPU dele e mando meu numero pra ela processar
        this->keyboard->getCpu()->receiveDigit(this->digit);
    }
}

// Se alguem perguntar qual numero eu guardo, devolvo ele aqui
Digit KeyDigitFon::getDigit(){
    return this->digit;
}