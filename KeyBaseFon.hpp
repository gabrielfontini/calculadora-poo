#pragma once // Garanto que esse arquivo so entra uma vez na compilacao
#include "core/Calculator.hpp" 

// Crio minha classe base para as teclas, herdando da interface Key que veio do core
class KeyBaseFon: public Key{
    protected: // Deixo protegido para que so as classes filhas (Digito, Operacao, etc) acessem direto
        Keyboard* keyboard; // Guardo um ponteiro para saber a qual teclado essa tecla pertence
        Symbol symbol; // Guardo o simbolo (texto) que aparece na tecla

    public: // Daqui pra baixo todo mundo pode acessar
        KeyBaseFon(Symbol); // Construtor que pede o simbolo na hora de criar a tecla
        
        Keyboard* getKeyboard(); // Metodo pra descobrir quem é o teclado dono dessa tecla
        void setKeyboard(Keyboard*); // Metodo pra conectar essa tecla num teclado

        Symbol getSymbol(); // Metodo pra saber qual é o simbolo dessa tecla

};