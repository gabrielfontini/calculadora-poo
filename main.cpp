#include <iostream>
#include <string>
#include <cstdlib>
#include <stdexcept> 
#include <windows.h>

// INCLUDES DO PROJETO
#include "CpuFon.hpp"
#include "KeyboardFon.hpp"
#include "DisplayFon.hpp"
#include "core/BasicOperations.hpp"
#include "core/console.hpp" 

int main() {
    SetConsoleOutputCP(CP_UTF8);
    // 1. Instanciação
    // O DisplayFon usa a classe Console internamente para limpar a tela
    DisplayFon display(0); 
    
    CpuFon cpu;
    KeyboardFon keyboard;

    // 2. Conexão (Wiring)
    cpu.setDisplay(&display);
    keyboard.setCpu(&cpu);

    // Inicializa a CPU e limpa a tela pela primeira vez
    cpu.receiveControl(ON_CLEAR_ERROR);

    std::string input;

    // 3. Loop de Eventos
    while (true) {
        // Usa a classe estática Console real para posicionar o cursor
        // Ajustei a posição para não escrever em cima do display da calculadora
        Console::setCursor(12, 1); 
        std::cout << "Digite [Tecla] + Enter (ou 'exit'):                "; 
        
        Console::setCursor(12, 36); 
        std::cin >> input;

        if (input == "exit") break;

        Key* key = keyboard.findKey(input.c_str());

        if (key) {
            try {
                key->press();
                // O DisplayFon se atualiza automaticamente
            } catch (std::exception* e) {
                // Em caso de erro, mostra numa linha abaixo
                Console::setCursor(14, 1);
                std::cout << "Erro: " << e->what() << "                  ";
                delete e;
            }
        } else {
            Console::setCursor(14, 1);
            std::cout << "Tecla invalida!                            ";
        }
    }

    Console::clearScreen();
    return 0;
}