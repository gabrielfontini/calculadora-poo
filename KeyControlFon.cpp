#include "KeyControlFon.hpp" 

// Construtor: chamo a classe pai (KeyBaseFon) pra guardar o simbolo (texto) e guardo qual comando de controle (tipo IGUAL ou CLEAR) eu sou aqui
KeyControlFon::KeyControlFon(Control control, Symbol symbol) : KeyBaseFon(symbol), control(control) {}

// Metodo que roda quando eu aperto essa tecla de controle
void KeyControlFon::press() {
    // Confiro se essa tecla ta ligada num teclado de verdade
    if (this->keyboard) {
        // Se tiver teclado, pego a CPU dele e mando meu comando de controle pra ela agir
        this->keyboard->getCpu()->receiveControl(this->control);
    }
}

// Se alguem perguntar qual comando de controle eu guardo, devolvo ele aqui
Control KeyControlFon::getControl() {
    return this->control;
}