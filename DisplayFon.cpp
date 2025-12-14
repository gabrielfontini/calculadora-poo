#include "DisplayFon.hpp"
#include <iostream>

// Aqui defino minha matriz gigante com os desenhos dos numeros.
// Sao 3 dimensoes: [3 estilos][10 digitos (0-9)][5 linhas de altura pra desenhar]
const char* symbols[3][10][5] = {
    {{"████",
      "█  █",
      "█  █",
      "█  █",
      "████"}, 

     {"   █",
      "   █",
      "   █",
      "   █",
      "   █"}, 

     {"████",
      "   █",
      "████",
      "█   ",
      "████"}, 

     {"████",
      "   █",
      " ███",
      "   █",
      "████"}, 

     {"█  █",
      "█  █",
      "████",
      "   █",
      "   █"}, 

     {"████",
      "█   ",
      "████",
      "   █",
      "████"}, 

     {"████",
      "█   ",
      "████",
      "█  █",
      "████"}, 

     {"████",
      "   █",
      "   █",
      "   █",
      "   █"}, 

     {"████",
      "█  █",
      "████",
      "█  █",
      "████"}, 

     {"████",
      "█  █",
      "████",
      "   █",
      "████"}},
    
    {{" -- ",
      "|  |",
      "|  |",
      "|  |",
      " -- "}, 
      
     {"  | ",
      " || ",
      "  | ",
      "  | ",
      " ---"}, 

     {" -- ",
      "   |",
      " -- ",
      "|   ",
      " -- "},

     {" --- ",
      "    |",
      "  -- ",
      "    |",
      " --- "},

     {"|   |",
      "|   |",
      " --- ",
      "    |",
      "    |"},

     {" --- ",
      "|    ",
      " --- ",
      "    |",
      " --- "},

     {" --- ",
      "|    ",
      " --- ",
      "|   |",
      " --- "},

     {" ----",
      "    |",
      "   | ",
      "  |  ",
      " |   "},

     {" --- ",
      "|   |",
      " --- ",
      "|   |",
      " --- "},

     {" --- ",
      "|   |",
      " --- ",
      "    |",
      " --- "}},

    {{"*****",
      "*   *",
      "*   *",
      "*   *",
      "*****"},

     {"  * ",
      " ** ",
      "  * ",
      "  * ",
      "*****"},

     {"*****",
      "    *",
      "*****",
      "*    ",
      "*****"},

     {"*****",
      "    *",
      "  ** ",
      "    *",
      "*****"}, 

     {"*   *",
      "*   *",
      "*****",
      "    *",
      "    *"},

     {"*****",
      "*    ",
      "*****",
      "    *",
      "*****"}, 

     {"*****",
      "*    ",
      "*****",
      "*   *",
      "*****"}, 

     {"*****",
      "    *",
      "   * ",
      "  * ",
      " * "}, 

     {"*****",
      "*   *",
      "*****",
      "*   *",
      "*****"}, 

     {"*****",
      "*   *",
      "*****",
      "    *",
      "*****"}}
};

// Construtor: Quando crio o display, escolho o estilo visual.
DisplayFon::DisplayFon(int style) {
    // Confiro se o estilo escolhido existe (0 a 2), senao uso o padrao (0).
    if (style < 0 || style > 2) this->selectedStyle = 0;
    else this->selectedStyle = style;
}

// Funcao que apaga tudo e redesenha a tela atualizada.
void DisplayFon::refresh() {
    Console::clearScreen(); // Mando limpar o terminal.
    refreshControls(1, 1); // Desenho os indicadores (M, -, E).
    
    // Percorro todos os digitos que tenho guardados e desenho um por um.
    for (int i = 0; i < this->digitsCount; i++) {
        this->showDigit(this->digits[i], 1, i + 1);
    }
    // Movo o cursor pra longe pra nao atrapalhar o desenho.
    Console::setCursor(8, 1);
}

// Desenho os indicadores laterais (Memoria, Negativo, Erro).
void DisplayFon::refreshControls(int row, int col) {
    if (this->memory) { Console::setCursor(row, col); std::cout << "M"; } // Se memoria ta ativa, desenho M.
    if (this->negative) { Console::setCursor(row + 1, col); std::cout << "-"; } // Se for negativo, desenho o menos.
    if (this->error) { Console::setCursor(row + 2, col); std::cout << "E"; } // Se deu erro, desenho E.
}

// Desenho um numero especifico usando a matriz de simbolos.
void DisplayFon::showDigit(int digitIndex, int row, int col) {
    int colOffset = 8; // Dou um espaco inicial pra nao colar na esquerda.
    
    // Desenho as 5 linhas de altura do numero.
    for (int i = 0; i < 5; i++) {
        Console::setCursor(row + i, (col * 6) + colOffset); // Posiciono o cursor.
        std::cout << symbols[this->selectedStyle][digitIndex][i]; // Imprimo a fatia do numero.
    }
    
    // Se tiver virgula (ponto decimal) nessa posicao, desenho ela no rodape.
    if (this->decimalSeparatorPosition != 0 && this->decimalSeparatorPosition == col) {
        Console::setCursor(row + 4, (col * 6) + colOffset + 5);
        std::cout << ".";
    }
}

// Recebo um digito novo pra mostrar.
void DisplayFon::addDigit(Digit digit) {
    // Vejo se ja nao enchi a tela (maximo de digitos).
    if(this->digitsCount >= MAX_DIGITS) return;
    
    // Guardo o digito no meu array e aumento o contador.
    this->digits[this->digitsCount++] = digit;
    
    // Mando redesenhar a tela com o numero novo.
    this->refresh();
}

// Ativo a virgula decimal.
void DisplayFon::setDecimalSeparator() {
    // So coloco virgula se ainda nao tem, se tem numero na tela e se nao ta cheio.
    if (this->decimalSeparatorPosition == 0 && this->digitsCount > 0 && this->digitsCount < MAX_DIGITS){
        this->decimalSeparatorPosition = this->digitsCount; // Marco onde a virgula fica.
        this->refresh(); // Redesenho a tela.
    }
}

// Reseto o display todo.
void DisplayFon::clear() {
    this->digitsCount = 0; // Zero a contagem de numeros.
    this->decimalSeparatorPosition = 0; // Tiro a virgula.
    this->memory = false; // Apago memoria.
    this->negative = false; // Tiro sinal de menos.
    this->error = false; // Tiro erro.
    this->refresh(); // Limpo a tela visualmente.
}

// Ligo o indicador de memoria.
void DisplayFon::setMemory() { 
    this->memory = true; this->refresh(); 
}

// Ligo ou desligo o sinal de menos dependendo do sinal que recebi.
void DisplayFon::setSignal(Signal signal) { 
    this->negative = NEGATIVE == signal; this->refresh(); 
}

// Ligo o indicador de erro.
void DisplayFon::setError() { 
    this->error = true; this->refresh(); 
}