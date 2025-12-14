#pragma once // Garanto que esse arquivo so entra uma vez
#include "core/Calculator.hpp" 

// Defino minha classe de CPU, herdando da interface Cpu do core
class CpuFon : public Cpu {
    private:
    Display* display = nullptr; // Ponteiro pro display pra eu poder mandar desenhar, comeca nulo
    
    // Classe interna Operando: criei pra facilitar a vida e gerenciar os numeros (digitos, virgula, sinal) num lugar so
    class Operando  {
    private:
        Digit digits[Display::MAX_DIGITS]; // Array onde guardo os digitos do numero
        unsigned char count; // Contador pra saber quantos digitos eu tenho guardado
        unsigned char decimalSeparatorPosition; // Guardo a posicao da virgula (0 se nao tiver)
        Signal signal; // Guardo se o numero é positivo ou negativo
    
    public:
        Operando(); // Construtor pra inicializar o operando limpo
    
        // Metodos pra mexer no numero
        void clear(); // Limpa tudo do operando (reseta)
        void addDigit(Digit digit); // Adiciona um digito novo no array
        void setDecimalSeparator(); // Marca que agora tem uma virgula
        void setSignal(Signal s); // Define o sinal (positivo/negativo)
    
        // Conversores: facilitam a vida na hora de calcular
        double toDouble() const;       // Transforma meus digitos num double pra fazer a conta
        void fromDouble(double value); // Pega o resultado double e transforma de volta em digitos
    
        // Getters pra CPU poder ler e mandar pro display
        unsigned char getCount() const; // Quantos digitos tem
        Digit getDigitAt(unsigned char index) const; // Pega o digito numa posicao especifica
        unsigned char getDecimalSeparatorPosition() const; // Onde ta a virgula
        Signal getSignal() const; // Qual o sinal
    };

    // ESTADO DA CALCULADORA
    Operando operand1;        // Guardo o primeiro numero da conta (ex: o 10 em 10 + 5)
    Operando currentOperand;  // O numero que to digitando agora ou o resultado (ex: o 5 em 10 + 5)
    Operation* pendingOperation; // Ponteiro pra guardar a operacao pendente (ex: a soma)
    bool hasPendingOperation = false; // Flag pra eu saber se tem conta esperando pra ser feita
    bool enteringNumber = false; // Flag pra saber se o usuario ainda ta digitando o numero

    // LOGICA DA MEMORIA 
    double memoryValue = 0.0; // Variavel pra guardar o valor da memoria (M)
    bool memoryJustRead = false; // Flag pra saber se acabei de ler a memoria (pra limpar se apertar de novo)
    
    // METODOS PRIVADOS (minha logica interna)
    void reset(); // Reseta a CPU inteira pro estado inicial
    void calculate(); // Funcao que faz o calculo de verdade quando aperta igual ou outra operacao
    
    // Funcao pra operacoes que nao esperam o segundo numero (tipo raiz quadrada ou porcentagem imediata)
    void executeImmediate(Operation* op);
    
    // Funcao central que manda os dados atualizados pro display
    void updateDisplay();

public:
    // Declaracao do construtor da CPU
    CpuFon(); 

    void setDisplay(Display* display) override; // Conecta o display na CPU
    Display* getDisplay() override; // Retorna o display conectado
    void receiveDigit(Digit digit) override; // Recebe um digito do teclado
    void receiveOperation(Operation* op) override; // Recebe uma operacao do teclado
    void receiveControl(Control ctrl) override; // Recebe um comando de controle (igual, clear, etc)
};