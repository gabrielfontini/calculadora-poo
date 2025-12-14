#pragma once // Garante que esse arquivo so seja incluido uma vez
#include <map> 
#include <string> 
#include "core/Calculator.hpp" 
#include "KeyBaseFon.hpp" 

// Defino minha classe KeyboardFon herdando da interface Keyboard
class KeyboardFon : public Keyboard {
private:
    Cpu* cpu = nullptr; // Ponteiro pra CPU, comeca nulo pq ainda nao conectei
    
    std::map<std::string, Key*> keys; // Mapa que guarda as teclas, uso string pra achar elas

    void buildKeys(); // Funcao interna que vai criar e guardar as teclas no mapa

public:

    KeyboardFon(); // Construtor da classe
    ~KeyboardFon(); // Destrutor pra limpar a memoria das teclas depois

    void setCpu(Cpu* cpu) override; // Metodo pra conectar a CPU nesse teclado
    Cpu* getCpu() override; // Metodo pra pegar a CPU conectada

    Key* findKey(Symbol symbol) override; // Procura uma tecla especifica pelo simbolo dela

    void receiveDigit(Digit digit) override; // Recebe um digito e repassa
    void receiveOperation(Operation* operation) override; // Recebe uma operacao e repassa
    void receiveControl(Control control) override; // Recebe um controle e repassa
};