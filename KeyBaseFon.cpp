#include "KeyBaseFon.hpp" 

// Construtor: recebo o simbolo (texto) da tecla e ja inicializo a classe
KeyBaseFon::KeyBaseFon(Symbol symbol){
    this->symbol = symbol; // Guardo o simbolo na minha variavel interna pra nao perder
}

// Metodo pra retornar quem é o teclado dono dessa tecla
Keyboard* KeyBaseFon::getKeyboard(){
    return this->keyboard; // Devolvo o ponteiro do teclado que ta guardado aqui      
}

// Metodo pra conectar essa tecla num teclado especifico
void KeyBaseFon::setKeyboard(Keyboard* keyboard){
    this->keyboard = keyboard; // Guardo o ponteiro desse teclado na minha variavel
}

// Metodo pra saber qual simbolo essa tecla representa
Symbol KeyBaseFon::getSymbol(){
    return this->symbol; // Devolvo o simbolo (texto) pra quem pediu
}
