#include "KeyboardFon.hpp"

#include "KeyDigitFon.hpp"
#include "KeyOperationFon.hpp"
#include "KeyControlFon.hpp"
#include <stdexcept> // Estou incluindo essa lib aqui para garantir que o erro de runtime funcione, já que não posso alterar o arquivo original no core.
#include "core/BasicOperations.hpp"

#include <string>

// Construtor do teclado: assim que nasce, já manda criar as teclas.
KeyboardFon::KeyboardFon() {
    buildKeys();
}

// Destrutor: quando o teclado for destruído, preciso limpar a memória.
KeyboardFon::~KeyboardFon() {
    // Percorro o mapa de teclas.
    for (auto const& pair : keys) {
        // Deleto o objeto da tecla (pair.second é o ponteiro para a Key) para não vazar memória.
        delete pair.second;
    }
}

// Método responsável por instanciar e mapear todas as teclas da calculadora.
void KeyboardFon::buildKeys() {
    // TRUQUE PARA EVITAR MUDAR O CORE:
    // Usei static_cast<KeyBaseFon*> para resolver a ambiguidade do 'Diamond Problem'.
    // Isso diz ao compilador: "Use o caminho de herança do KeyBaseFon".
    
    // --- DIGITOS ---
    // Aqui estou criando cada tecla numérica, fazendo o cast para resolver a herança e associando ao símbolo (string "0", "1", etc).
    keys["0"] = static_cast<KeyBaseFon*>(new KeyDigitFon(ZERO, "0"));
    keys["1"] = static_cast<KeyBaseFon*>(new KeyDigitFon(ONE, "1"));
    keys["2"] = static_cast<KeyBaseFon*>(new KeyDigitFon(TWO, "2"));
    keys["3"] = static_cast<KeyBaseFon*>(new KeyDigitFon(THREE, "3"));
    keys["4"] = static_cast<KeyBaseFon*>(new KeyDigitFon(FOUR, "4"));
    keys["5"] = static_cast<KeyBaseFon*>(new KeyDigitFon(FIVE, "5"));
    keys["6"] = static_cast<KeyBaseFon*>(new KeyDigitFon(SIX, "6"));
    keys["7"] = static_cast<KeyBaseFon*>(new KeyDigitFon(SEVEN, "7"));
    keys["8"] = static_cast<KeyBaseFon*>(new KeyDigitFon(EIGHT, "8"));
    keys["9"] = static_cast<KeyBaseFon*>(new KeyDigitFon(NINE, "9"));

    // --- OPERAÇÕES ---
    // Crio as teclas de operação. Note que dou um 'new' na Operação (ex: Sum) e passo para a tecla.
    keys["+"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Sum(), "+"));
    keys["-"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Subtraction(), "-"));
    keys["*"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Multiplication(), "*"));
    keys["/"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Division(), "/")); 
    keys["%"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Percentage(), "%"));
    keys["v"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new SquareRoot(), "v"));
    
    // Novas operações
    // Adicionando as operações extras que implementei (Exponenciação e Log Natural).
    keys["^"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new Exponentiation(), "^"));
    keys["ln"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new NaturalLogarithm(), "ln"));
    keys["yroot"] = static_cast<KeyBaseFon*>(new KeyOperationFon(new NthRoot(), "y√"));

    // --- CONTROLES ---
    // Crio as teclas de controle (Igual, Clear, Ponto, Memória, OFF).
    keys["="] = static_cast<KeyBaseFon*>(new KeyControlFon(EQUAL, "="));
    keys["C"] = static_cast<KeyBaseFon*>(new KeyControlFon(ON_CLEAR_ERROR, "C"));
    keys["."] = static_cast<KeyBaseFon*>(new KeyControlFon(DECIMAL_SEPARATOR, "."));
    keys["M+"] = static_cast<KeyBaseFon*>(new KeyControlFon(MEMORY_SUM, "M+"));
    keys["M-"] = static_cast<KeyBaseFon*>(new KeyControlFon(MEMORY_SUBTRACTION, "M-"));
    keys["MRC"] = static_cast<KeyBaseFon*>(new KeyControlFon(MEMORY_READ_CLEAR, "MRC"));
    keys["OFF"] = static_cast<KeyBaseFon*>(new KeyControlFon(OFF, "OFF"));
    
    // Loop final para avisar a todas as teclas criadas que EU sou o teclado delas.
    for (auto const& pair : keys) {
        pair.second->setKeyboard(this);
    }
}

// Conecta a CPU a este teclado.
void KeyboardFon::setCpu(Cpu* cpu) {
    this->cpu = cpu;
}

// Retorna a CPU conectada.
Cpu* KeyboardFon::getCpu() {
    return this->cpu;
}

// Procura uma tecla baseada no símbolo (texto) recebido.
Key* KeyboardFon::findKey(Symbol symbol) {
    // Converto o Symbol (char*) para string para garantir que a busca no mapa funcione por texto e não por endereço de memória.
    std::string s = symbol;
    
    // Verifico se a chave existe no mapa.
    if (keys.count(s)) {
        return keys[s]; // Se achar, retorna o ponteiro da tecla.
    }
    return nullptr; // Se não achar, retorna nulo.
}

// Recebe um dígito (vindo da tecla) e repassa para a CPU.
void KeyboardFon::receiveDigit(Digit digit) {
    // Só mando se a CPU estiver conectada (não for nula).
    if (this->cpu) this->cpu->receiveDigit(digit);
}

// Recebe uma operação (vindo da tecla) e repassa para a CPU.
void KeyboardFon::receiveOperation(Operation* operation) {
    // Repassa a operação para a CPU processar.
    if (this->cpu) this->cpu->receiveOperation(operation);
}

// Recebe um comando de controle (vindo da tecla) e repassa para a CPU.
void KeyboardFon::receiveControl(Control control) {
    // Repassa o comando de controle para a CPU agir.
    if (this->cpu) this->cpu->receiveControl(control);
}