#define CATCH_CONFIG_MAIN 
#include "catch.hpp"

#include <iostream>
#include <string>
#include <cstdio>
#include <cmath>
#include <iomanip> 
#include <sstream> 

// ========================================================================
// TRUQUE PARA TESTES (WHITE-BOX TESTING)
// Define 'private' como 'public' ANTES de incluir a classe CpuFon.
// Isso permite que o teste verifique o estado interno (currentOperand).
// ========================================================================
#define private public
#include "../CpuFon.hpp"
#undef private
// ========================================================================

#include "../core/BasicOperations.hpp" 
#include "../core/OperationFactory.hpp" 

// ========================================================================
// 1. MOCK DISPLAY CORRIGIDO
// ========================================================================
class MockDisplay : public Display {
public:
    std::string buffer = "";
    bool memoryOn = false;
    bool errorOn = false;
    bool isNegative = false;

    void clear() override {
        buffer = "";
        errorOn = false;
        isNegative = false;
    }

    void addDigit(Digit d) override {
        buffer += std::to_string((int)d);
    }

    void setDecimalSeparator() override {
        if (buffer.find('.') == std::string::npos)
            buffer += ".";
    }

    void setMemory() override { memoryOn = true; }
    
    // Método auxiliar para testes de memória
    void resetMemoryFlag() { memoryOn = false; }

    void setSignal(Signal s) override { isNegative = (s == NEGATIVE); }
    
    void setError() override { 
        errorOn = true; 
        buffer = "ERROR"; 
    }

    std::string getText() {
        if (errorOn) return "ERROR";
        
        // CORREÇÃO: Convertemos o ternário para std::string antes de somar
        std::string prefix = isNegative ? "-" : "";
        
        if (buffer.empty()) return prefix + "0";
        return prefix + buffer;
    }
};

// ========================================================================
// HELPER FUNCTIONS
// ========================================================================

void clearStateFile() {
    std::remove("calc.state");
}

// Helper para arredondar doubles para evitar erros de precisão flutuante nos testes
double round_to_decimal_places(double value, int precision = 5) {
    double factor = std::pow(10.0, precision);
    return std::round(value * factor) / factor;
}

// Simula a entrada de um número (versão corrigida que não reseta operação pendente)
void typeNumber(CpuFon& cpu, double value) {
    // Se a CPU não estiver no modo de entrada de número (ex: logo após apertar +),
    // precisamos limpar o operando atual para começar a digitar o novo número.
    if (!cpu.enteringNumber) {
        cpu.currentOperand.clear();
        cpu.enteringNumber = true;
    }

    // Injeta o valor diretamente
    cpu.currentOperand.fromDouble(value);
}

// ========================================================================
// 2. CASOS DE TESTE (27 Sections no total)
// ========================================================================

TEST_CASE("1. Operacoes Matematicas Basicas", "[math]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);

    SECTION("Soma: 10 + 20 = 30") {
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Sum());
        cpu.receiveDigit(TWO); cpu.receiveDigit(ZERO);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "30");
    }

    SECTION("Subtracao: 30 - 5 = 25") {
        cpu.receiveDigit(THREE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Subtraction());
        cpu.receiveDigit(FIVE);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "25");
    }

    SECTION("Multiplicacao: 6 * 6 = 36") {
        cpu.receiveDigit(SIX);
        cpu.receiveOperation(new Multiplication());
        cpu.receiveDigit(SIX);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "36");
    }

    SECTION("Divisao: 50 / 2 = 25") {
        cpu.receiveDigit(FIVE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Division());
        cpu.receiveDigit(TWO);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "25");
    }

    SECTION("Porcentagem na Soma: 100 + 10% = 110") {
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Sum());
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Percentage());
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "110");
    }

    SECTION("Porcentagem na Multiplicacao: 50 * 50% = 25") {
        cpu.receiveDigit(FIVE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Multiplication());
        cpu.receiveDigit(FIVE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Percentage());
        cpu.receiveControl(EQUAL); // Confirma
        REQUIRE(display.getText() == "25");
    }

    SECTION("Raiz Quadrada: sqrt(81) = 9") {
        cpu.receiveDigit(EIGHT); cpu.receiveDigit(ONE);
        cpu.receiveOperation(new SquareRoot());
        REQUIRE(display.getText() == "9");
    }
}

TEST_CASE("2. Validacao de Erros", "[error]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);

    SECTION("Divisao por Zero deve dar ERROR") {
        cpu.receiveDigit(FIVE);
        cpu.receiveOperation(new Division());
        cpu.receiveDigit(ZERO);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "ERROR");
    }

    SECTION("Raiz Quadrada de Negativo deve dar ERROR") {
        // Gera -9
        cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Subtraction());
        cpu.receiveDigit(NINE);
        cpu.receiveControl(EQUAL); 
        
        cpu.receiveOperation(new SquareRoot());
        REQUIRE(display.getText() == "ERROR");
    }

    SECTION("Botao ON/C recupera do estado de erro") {
        // Gera erro
        cpu.receiveDigit(FIVE);
        cpu.receiveOperation(new Division());
        cpu.receiveDigit(ZERO);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "ERROR");

        // Recupera
        cpu.receiveControl(ON_CLEAR_ERROR);
        REQUIRE(display.getText() == "0");
        REQUIRE(display.errorOn == false);
    }
}

TEST_CASE("3. Operacoes com Memoria (M+, M-, MR, MC)", "[memory]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);
    display.resetMemoryFlag();

    SECTION("M+ Adiciona a memoria") {
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO); // 10
        cpu.receiveControl(MEMORY_SUM);
        REQUIRE(display.memoryOn == true);
        
        // Limpa display e le memoria
        cpu.receiveControl(ON_CLEAR_ERROR);
        cpu.receiveControl(MEMORY_READ_CLEAR);
        REQUIRE(display.getText() == "10");
    }

    SECTION("M- Subtrai da memoria") {
        // Coloca 20 na memória
        cpu.receiveDigit(TWO); cpu.receiveDigit(ZERO);
        cpu.receiveControl(MEMORY_SUM);

        // Subtrai 5
        cpu.receiveDigit(FIVE);
        cpu.receiveControl(MEMORY_SUBTRACTION);

        // Verifica se ficou 15
        cpu.receiveControl(ON_CLEAR_ERROR);
        cpu.receiveControl(MEMORY_READ_CLEAR);
        REQUIRE(display.getText() == "15");
    }

    SECTION("MR (Memory Read) traz valor para calculo") {
        // Memoria = 5
        cpu.receiveDigit(FIVE);
        cpu.receiveControl(MEMORY_SUM);

        // 10 + MR (5) = 15
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO);
        cpu.receiveOperation(new Sum());
        cpu.receiveControl(MEMORY_READ_CLEAR); // Traz 5
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "15");
    }

    SECTION("MC (Memory Clear) zera memoria") {
        // Memoria = 10
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO);
        cpu.receiveControl(MEMORY_SUM);
        REQUIRE(display.memoryOn == true);

        cpu.receiveControl(ON_CLEAR_ERROR);
        
        // Primeiro toque: Read
        cpu.receiveControl(MEMORY_READ_CLEAR); 
        REQUIRE(display.getText() == "10");

        // Segundo toque: Clear
        cpu.receiveControl(MEMORY_READ_CLEAR); 
        
        // Terceiro toque: Read (deve ser 0)
        cpu.receiveControl(ON_CLEAR_ERROR);
        cpu.receiveControl(MEMORY_READ_CLEAR);
        REQUIRE(display.getText() == "0");
    }
}

TEST_CASE("4. Manipulacao de Decimais", "[decimal]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);

    SECTION("Numero decimal simples: 10.5") {
        cpu.receiveDigit(ONE); cpu.receiveDigit(ZERO);
        cpu.receiveControl(DECIMAL_SEPARATOR);
        cpu.receiveDigit(FIVE);
        REQUIRE(display.getText() == "10.5");
    }

    SECTION("Ponto no inicio: .5 = 0.5") {
        cpu.receiveControl(DECIMAL_SEPARATOR);
        cpu.receiveDigit(FIVE);
        REQUIRE(display.getText() == "0.5");
    }

    SECTION("Ignorar multiplos pontos: 1.2.3 = 1.23") {
        cpu.receiveDigit(ONE);
        cpu.receiveControl(DECIMAL_SEPARATOR);
        cpu.receiveDigit(TWO);
        cpu.receiveControl(DECIMAL_SEPARATOR); // Ignora
        cpu.receiveDigit(THREE);
        REQUIRE(display.getText() == "1.23");
    }
}

TEST_CASE("5. Persistencia de Estado (Save/Restore)", "[persistence]") {
    MockDisplay display;
    clearStateFile();

    SECTION("Salvar Operando e Recuperar") {
        {
            CpuFon cpu1;
            cpu1.setDisplay(&display); 
            cpu1.receiveDigit(NINE); cpu1.receiveDigit(NINE);
            cpu1.receiveControl(OFF); // Salva 99
        } 

        CpuFon cpu2; 
        cpu2.setDisplay(&display); 
        REQUIRE(display.getText() == "99");
    }

    SECTION("Salvar Operacao Pendente") {
        {
            CpuFon cpu1;
            cpu1.setDisplay(&display);
            // 50 + ... OFF
            cpu1.receiveDigit(FIVE); cpu1.receiveDigit(ZERO);
            cpu1.receiveOperation(new Sum());
            cpu1.receiveControl(OFF);
        }

        CpuFon cpu2; 
        cpu2.setDisplay(&display);
        REQUIRE(display.getText() == "50");

        // Continua: ... 50 = 100
        cpu2.receiveDigit(FIVE); cpu2.receiveDigit(ZERO);
        cpu2.receiveControl(EQUAL);
        REQUIRE(display.getText() == "100");
    }

    SECTION("Salvar Memoria") {
        {
            CpuFon cpu1;
            cpu1.setDisplay(&display);
            cpu1.receiveDigit(SEVEN);
            cpu1.receiveControl(MEMORY_SUM); // Memoria = 7
            cpu1.receiveControl(OFF);
        }

        CpuFon cpu2;
        cpu2.setDisplay(&display);
        REQUIRE(display.memoryOn == true); // Indicador deve estar ligado

        cpu2.receiveControl(ON_CLEAR_ERROR);
        cpu2.receiveControl(MEMORY_READ_CLEAR);
        REQUIRE(display.getText() == "7");
    }
}

TEST_CASE("6. Fluxos Complexos", "[complex]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);

    SECTION("Troca de Operacao: 5 + * 4 = 20") {
        cpu.receiveDigit(FIVE);
        cpu.receiveOperation(new Sum());
        // Usuário mudou de ideia
        cpu.receiveOperation(new Multiplication());
        cpu.receiveDigit(FOUR);
        cpu.receiveControl(EQUAL);
        REQUIRE(display.getText() == "20");
    }

    SECTION("Calculo Continuo: 1 + 1 + 1 + = 3") {
        cpu.receiveDigit(ONE);
        cpu.receiveOperation(new Sum());
        cpu.receiveDigit(ONE);
        cpu.receiveOperation(new Sum()); // Executa 1+1=2
        REQUIRE(display.getText() == "2");
        
        cpu.receiveDigit(ONE);
        cpu.receiveControl(EQUAL); // Executa 2+1=3
        REQUIRE(display.getText() == "3");
    }
}

TEST_CASE("7. Novas Operacoes: Exponenciacao e Logaritmo", "[new_operations]") {
    MockDisplay display;
    CpuFon cpu;
    cpu.setDisplay(&display);
    cpu.receiveControl(ON_CLEAR_ERROR);

    // --- Exponenciação ---
    SECTION("Exponenciacao: 2^3 = 8") {
        typeNumber(cpu, 2); 
        cpu.receiveOperation(new Exponentiation());
        typeNumber(cpu, 3);
        cpu.receiveControl(EQUAL);
        
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == 8.0);
    }

    SECTION("Exponenciacao: 10^0.5 (Raiz de 10) = ~3.162277") {
        typeNumber(cpu, 10); 
        cpu.receiveOperation(new Exponentiation());
        typeNumber(cpu, 0.5); 
        cpu.receiveControl(EQUAL);
        
        double expected = std::sqrt(10.0);
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == round_to_decimal_places(expected));
    }

    // --- Logaritmo Natural ---
    SECTION("Logaritmo Natural: ln(e) = 1") {
        typeNumber(cpu, std::exp(1.0)); 
        cpu.receiveOperation(new NaturalLogarithm());
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == 1.0);
    }
    
    SECTION("Logaritmo Natural: ln(1) = 0") {
        typeNumber(cpu, 1);
        cpu.receiveOperation(new NaturalLogarithm());
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == 0.0);
    }

    // --- Validação ---
    SECTION("Logaritmo Natural de Zero deve dar ERROR") {
        typeNumber(cpu, 0);
        cpu.receiveOperation(new NaturalLogarithm());
        REQUIRE(display.getText() == "ERROR");
    }

    SECTION("Logaritmo Natural de Negativo deve dar ERROR") {
        typeNumber(cpu, -5);
        cpu.receiveOperation(new NaturalLogarithm());
        REQUIRE(display.getText() == "ERROR");
    }
    
    SECTION("Fluxo Complexo: ln(10) ^ 2") {
        typeNumber(cpu, 10);
        cpu.receiveOperation(new NaturalLogarithm()); 
        double ln10 = cpu.currentOperand.toDouble(); // Pega resultado intermediário

        cpu.receiveOperation(new Exponentiation()); 
        typeNumber(cpu, 2);
        cpu.receiveControl(EQUAL);
        
        double expected = std::pow(ln10, 2.0);
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == round_to_decimal_places(expected));
    }

    // --- Raiz de X com radical Y (Binária) ---
    SECTION("Raiz Cubica: Raiz 3 de 27 = 3") {
        // Digito a base (27)
        typeNumber(cpu, 27); 
        
        // Chamo a nova operacao
        cpu.receiveOperation(new NthRoot());
        
        // Digito o radical (3)
        typeNumber(cpu, 3);
        
        // Aperto Igual
        cpu.receiveControl(EQUAL);
        
        // Espero 3 (pois 3*3*3 = 27)
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == 3.0);
    }

    SECTION("Raiz Quadrada Manual: Raiz 2 de 16 = 4") {
        typeNumber(cpu, 16); 
        cpu.receiveOperation(new NthRoot());
        typeNumber(cpu, 2);
        cpu.receiveControl(EQUAL);
        
        REQUIRE(round_to_decimal_places(cpu.currentOperand.toDouble()) == 4.0);
    }

    SECTION("Raiz com radical Zero deve dar ERROR") {
        typeNumber(cpu, 10);
        cpu.receiveOperation(new NthRoot());
        typeNumber(cpu, 0); // Radical 0 não existe
        cpu.receiveControl(EQUAL);
        
        REQUIRE(display.getText() == "ERROR");
    }
}