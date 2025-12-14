#pragma once // Garante que esse arquivo so entra uma vez na compilacao
#include "core/Calculator.hpp" 
#include "KeyBaseFon.hpp" 

// Defino a classe da tecla de operacao, herdando da minha base e da interface de operacao do core
class KeyOperationFon: public KeyBaseFon, public KeyOperation {
    Operation* operation; // Variavel pra guardar qual operacao essa tecla executa (tipo Soma ou Divisao)

public:
    // Construtor que recebe a operacao concreta e o simbolo (texto) da tecla
    KeyOperationFon(Operation* op, Symbol s);

    void press() override; // Metodo que define o que acontece quando aperto a tecla

    Operation* getOperation() override; // Metodo que retorna a operacao guardada nessa tecla

    // Aqui eu forco o uso das implementacoes que ja fiz na KeyBaseFon pra resolver a ambiguidade da heranca multipla
    void setKeyboard(Keyboard* keyboard) override { KeyBaseFon::setKeyboard(keyboard); }
    Keyboard* getKeyboard() override { return KeyBaseFon::getKeyboard(); }
    Symbol getSymbol() override { return KeyBaseFon::getSymbol(); }
};