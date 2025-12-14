#pragma once // Garanto que esse arquivo so entra uma vez na compilacao
#include "core/console.hpp" 
#include "core/Calculator.hpp" 

// Defino minha classe de display visual, herdando da interface Display
class DisplayFon : public Display {
private:
    static const unsigned char MAX_DIGITS = 8; // Defino que o maximo de digitos na tela é 8
    Digit digits[MAX_DIGITS]; // Crio um array pra guardar os digitos que estao na tela agora
    unsigned char digitsCount = 0; // Contador pra saber quantos digitos eu ja tenho guardado
    unsigned char decimalSeparatorPosition = 0; // Guardo a posicao onde a virgula deve aparecer (0 = sem virgula)
    bool error = false; // Flag pra saber se devo mostrar o indicador de Erro
    bool memory = false; // Flag pra saber se devo mostrar o indicador de Memoria (M)
    bool negative = false; // Flag pra saber se o numero é negativo (-)
    int selectedStyle = 0; // Variavel pra escolher qual estilo de fonte ASCII vou usar

    void refresh(); // Funcao interna que limpa e redesenha a tela toda
    void refreshControls(int row, int col); // Funcao interna pra desenhar so os indicadores (M, E, -)
    void showDigit(int digitIndex, int row, int col); // Funcao interna pra desenhar um unico digito na posicao certa

public:
    DisplayFon(int style = 0); // Construtor que aceita um estilo opcional (padrao é 0)
    void addDigit(Digit digit); // Metodo pra receber um digito e colocar na tela
    void setDecimalSeparator(); // Metodo pra ativar a virgula decimal
    void clear(); // Metodo pra limpar tudo da tela (resetar)
    void setMemory(); // Metodo pra ligar a luzinha da memoria
    void setSignal(Signal); // Metodo pra definir se mostro o sinal de menos ou nao
    void setError(); // Metodo pra ligar o aviso de erro
};