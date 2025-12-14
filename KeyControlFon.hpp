#pragma once // Garanto que esse arquivo so entra uma vez na compilacao pra nao dar erro
#include "core/Calculator.hpp" 
#include "KeyBaseFon.hpp" 

// Defino a classe da tecla de controle (tipo =, C, OFF), herdando da minha base e da interface de controle
class KeyControlFon : public KeyBaseFon, public KeyControl {
    Control control; // Variavel pra guardar qual comando essa tecla faz (tipo limpar tela ou dar igual)

public:
    // Construtor que recebe o comando especifico e o simbolo (texto) da tecla
    KeyControlFon(Control, Symbol);
    
    void press() override; // Metodo que define o que acontece quando eu aperto essa tecla
    Control getControl() override; // Metodo que devolve qual comando eu sou

    // Essas linhas resolvem a ambiguidade da heranca multipla, forçando usar as funcoes que ja fiz na KeyBaseFon
    void setKeyboard(Keyboard* keyboard) override { KeyBaseFon::setKeyboard(keyboard); }
    Keyboard* getKeyboard() override { return KeyBaseFon::getKeyboard(); }
    Symbol getSymbol() override { return KeyBaseFon::getSymbol(); }
};