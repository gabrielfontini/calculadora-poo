#include <stdexcept> 
#include "CpuFon.hpp" 
#include <cmath> 
#include <string>
#include <vector> 
#include "core/Calculator.hpp" 
#include "core/BasicOperations.hpp" 
#include "core/OperationFactory.hpp" 
#include <fstream> 
#include <cstdio>  

// Construtor do Operando (o numero interno)
CpuFon::Operando::Operando() {
    this->clear(); // Ja nasco limpando tudo
}

// Reseta o operando pro estado zero
void CpuFon::Operando::clear() {
    this->count = 1; // Tenho 1 digito
    this->digits[0] = ZERO; // Esse digito é zero
    this->decimalSeparatorPosition = 0; // Sem virgula
    this->signal = POSITIVE; // Positivo
}

// Adiciona um digito no numero que to montando
void CpuFon::Operando::addDigit(Digit digit) {
    // Se so tem um zero e nao tem virgula, eu substituo esse zero pelo novo digito
    if (this->count == 1 && this->digits[0] == ZERO && this->decimalSeparatorPosition == 0) {
        this->digits[0] = digit;
        return;
    }
    // Se ainda cabe digito no display, adiciono no array e aumento o contador
    if (this->count < Display::MAX_DIGITS) { 
        this->digits[this->count++] = digit;
    }
}

// Bota a virgula decimal
void CpuFon::Operando::setDecimalSeparator() {
    // So boto se ainda nao tiver uma virgula (0)
    if (this->decimalSeparatorPosition == 0) {
        this->decimalSeparatorPosition = this->count; // Marco a posicao atual como a da virgula
    }
}

// Muda o sinal do numero
void CpuFon::Operando::setSignal(Signal s) {
    this->signal = s;
}

// Transforma meu array de digitos num double pra poder fazer conta
double CpuFon::Operando::toDouble() const {
    double value = 0.0;
    long long integerPart = 0;
    
    // Descubro onde para a parte inteira (se nao tem virgula, é tudo)
    int separator = (this->decimalSeparatorPosition == 0) ? this->count : this->decimalSeparatorPosition;

    // Monto a parte inteira multiplicando por 10
    for (int i = 0; i < separator; i++) {
        integerPart = integerPart * 10 + this->digits[i];
    }
    value = static_cast<double>(integerPart);

    // Se tiver virgula, calculo a parte fracionaria
    if (this->decimalSeparatorPosition > 0) {
        double decimalPart = 0.0;
        // Vou de tras pra frente dividindo por 10 pra montar os decimais
        for (int i = this->count - 1; i >= this->decimalSeparatorPosition; i--) {
            decimalPart = (decimalPart + this->digits[i]) / 10.0;
        }
        value += decimalPart;
    }

    // Se o sinal for negativo, inverto o valor
    return (this->signal == NEGATIVE) ? -value : value;
}

// Pega um resultado double e transforma de volta nos meus digitos
void CpuFon::Operando::fromDouble(double value) {
    this->clear(); // Limpo antes de começar

    // Trato o sinal
    if (value < 0) {
        this->signal = NEGATIVE;
        value = -value;
    } else {
        this->signal = POSITIVE;
    }

    // Se for zero, facil
    if (value == 0.0) {
        this->digits[0] = ZERO;
        this->count = 1;
        return;
    }

    // Uso string pra facilitar a conversao digito a digito
    std::string s = std::to_string(value);

    // Limpo zeros desnecessarios no final
    s.erase(s.find_last_not_of('0') + 1, std::string::npos);
    if (s.back() == '.') s.pop_back(); // Se sobrou ponto no final, tiro

    // Corto a string se for maior que o display aguenta
    if (s.length() > Display::MAX_DIGITS + (s.find('.') != std::string::npos ? 1 : 0)) {
        s = s.substr(0, Display::MAX_DIGITS + (s.find('.') != std::string::npos ? 1 : 0));
    }
    
    this->count = 0;
    this->decimalSeparatorPosition = 0; 
    // Percorro a string preenchendo meu array
    for (char c : s) {
        if (c == '.') {
            this->setDecimalSeparator();
        } else {
            if (this->count < Display::MAX_DIGITS) { 
                 this->digits[this->count++] = (Digit)(c - '0'); // Converto char pra enum Digit
            }
        }
    }
    // Garantia se der algo errado e ficar vazio, boto zero
    if (this->count == 0) {
        this->addDigit(ZERO);
    }
}

// Getters basicos pro operando
unsigned char CpuFon::Operando::getCount() const { return this->count; }
Digit CpuFon::Operando::getDigitAt(unsigned char index) const { return this->digits[index]; }
unsigned char CpuFon::Operando::getDecimalSeparatorPosition() const { return this->decimalSeparatorPosition; }
Signal CpuFon::Operando::getSignal() const { return this->signal; }

// Construtor da CPU
CpuFon::CpuFon() {
    // Tento abrir o arquivo de save state
    std::ifstream file("calc.state", std::ios::binary);

    this->pendingOperation = nullptr; 
    this->memoryValue = 0.0; 

    // Se o arquivo existe e ta bom, carrego tudo
    if (file.good()) {
        std::cout << "Carregando estado..." << std::endl;
        
        // Leio byte a byte pra dentro das minhas variaveis
        file.read(reinterpret_cast<char*>(&this->operand1), sizeof(this->operand1));
        file.read(reinterpret_cast<char*>(&this->currentOperand), sizeof(this->currentOperand));
        file.read(reinterpret_cast<char*>(&this->hasPendingOperation), sizeof(bool));
        file.read(reinterpret_cast<char*>(&this->enteringNumber), sizeof(bool));
        file.read(reinterpret_cast<char*>(&this->memoryValue), sizeof(double));

        // Se tinha operacao pendente, preciso saber qual era pelo nome
        if (this->hasPendingOperation) {
            size_t nameSize = 0;
            file.read(reinterpret_cast<char*>(&nameSize), sizeof(size_t)); 
            
            if(nameSize > 0) {
                std::vector<char> buffer(nameSize + 1); 
                file.read(buffer.data(), nameSize);
                buffer[nameSize] = '\0'; 
                std::string opName = buffer.data();
                
                // Uso a Fabrica pra recriar a classe da operacao (ex: Sum, Div) usando o nome string
                auto opUnique = OperationFactory::create(opName);
                if (opUnique) {
                    this->pendingOperation = opUnique.release(); // Pego o ponteiro cru
                } else {
                    // Se falhar, reseto a pendencia
                    this->hasPendingOperation = false;
                    this->pendingOperation = nullptr;
                }
            }
        }
        file.close();
        std::remove("calc.state"); // Apago o save depois de carregar (load once)
        this->memoryJustRead = false;
        
    } else {
        // Se nao tem save, inicio zerado
        this->hasPendingOperation = false;
        this->enteringNumber = false;
        this->memoryJustRead = false;
        this->memoryValue = 0.0;
    }
}

// Conecto o display
void CpuFon::setDisplay(Display* display) {
    this->display = display;
    this->updateDisplay(); // Ja mando desenhar o estado atual
}

Display* CpuFon::getDisplay() {
    return this->display;
}

// Funcao central que pega meu estado interno e manda pro display desenhar
void CpuFon::updateDisplay() {
    if (!this->display) return;
    
    display->clear(); // Limpo a tela antes de desenhar
    
    // Se tem algo na memoria, ligo o indicador M
    if (this->memoryValue != 0.0) display->setMemory();
    
    // Mando o sinal atual
    display->setSignal(this->currentOperand.getSignal());
    
    unsigned char separatorPos = this->currentOperand.getDecimalSeparatorPosition();
    // Mando digito por digito
    for (unsigned char i = 0; i < this->currentOperand.getCount(); i++) {
        // Se chegou na hora da virgula, aviso o display
        if (separatorPos > 0 && i == separatorPos) {
            display->setDecimalSeparator();
        }
        display->addDigit(this->currentOperand.getDigitAt(i));
    }
}

// Reseto tudo da CPU (tecla C)
void CpuFon::reset() {
    this->operand1.clear();
    this->currentOperand.clear();
    this->hasPendingOperation = false;
    this->pendingOperation = nullptr;
    this->enteringNumber = false;
    this->memoryJustRead = false;
    this->updateDisplay();
}

// Recebi um digito do teclado
void CpuFon::receiveDigit(Digit digit) {
    // Se eu nao tava digitando numero (ex: acabei de apertar +), limpo pra começar um novo
    if (!this->enteringNumber) {
        this->currentOperand.clear();
        this->enteringNumber = true;
    }
    this->currentOperand.addDigit(digit);
    this->updateDisplay(); // Atualizo a tela
    this->memoryJustRead = false; // Se digitei, nao to mais lendo memoria
}

// Recebi uma operacao (+, -, raiz, etc)
void CpuFon::receiveOperation(Operation* op) {
    // Se for operacao imediata (tipo raiz ou ln), executo na hora
    if (op->getType() == Operation::EARLY) { 
        this->executeImmediate(op);
    } 
    else {
        // Se for operacao lazy (+, -) e ja tinha outra pendente, calculo a anterior antes (ex: 1+2+)
        if (this->hasPendingOperation && this->enteringNumber) {
            this->calculate();
        }
        // Guardo o numero atual como primeiro operando
        this->operand1 = this->currentOperand;
        // Guardo a nova operacao pra fazer depois
        this->pendingOperation = op;
        this->hasPendingOperation = true;
        this->enteringNumber = false; // Paro de digitar numero
    }
}

// Recebi controle (=, C, M+, etc)
void CpuFon::receiveControl(Control ctrl) {
    switch (ctrl) {
        case ON_CLEAR_ERROR:
            this->reset(); // Limpo tudo
            break;
        case EQUAL:
            // Se tem conta pendente, calculo
            if (this->hasPendingOperation) this->calculate();
            this->enteringNumber = false; 
            break;
        case DECIMAL_SEPARATOR:
            // Se nao tava digitando, começo agora (ex: apertar . do nada vira 0.)
            if (!this->enteringNumber) { 
                 this->currentOperand.clear(); 
                 this->enteringNumber = true; 
            }
            this->currentOperand.setDecimalSeparator();
            this->updateDisplay();
            break;
        
        case MEMORY_SUM: {
            // Calculo o que ta na tela antes de somar na memoria
            if (this->hasPendingOperation) this->calculate();
            
            Sum sumOp; 
            // Somo na memoria
            this->memoryValue = sumOp.calculate(this->memoryValue, this->currentOperand.toDouble());
            
            this->enteringNumber = false;
            if(this->display) this->display->setMemory(); // Acendo o M
            this->memoryJustRead = false; 
            break;
        }

        case MEMORY_SUBTRACTION: {
             if (this->hasPendingOperation) this->calculate();
            
            Subtraction subOp;
            // Subtraio da memoria
            this->memoryValue = subOp.calculate(this->memoryValue, this->currentOperand.toDouble());
            
            this->enteringNumber = false;
            if(this->display) this->display->setMemory();
            this->memoryJustRead = false; 
            break;
        }

        case MEMORY_READ_CLEAR:
            // Se apertei MRC duas vezes seguidas, limpo a memoria
            if (this->memoryJustRead) {
                this->memoryValue = 0.0;
                this->reset(); 
            } else {
                // Senao, trago o valor da memoria pra tela
                this->currentOperand.fromDouble(this->memoryValue);
                this->enteringNumber = false; 
            }
            this->updateDisplay();
            this->memoryJustRead = !this->memoryJustRead; // Inverto o estado
            break;
        
        case OFF: {
            std::cout << "Salvando estado..." << std::endl;
            std::ofstream file("calc.state", std::ios::binary);

            // Salvo tudo num arquivo binario pra recuperar depois
            if (file.is_open()) {
                file.write(reinterpret_cast<const char*>(&this->operand1), sizeof(this->operand1));
                file.write(reinterpret_cast<const char*>(&this->currentOperand), sizeof(this->currentOperand));
                file.write(reinterpret_cast<const char*>(&this->hasPendingOperation), sizeof(bool));
                file.write(reinterpret_cast<const char*>(&this->enteringNumber), sizeof(bool));
                file.write(reinterpret_cast<const char*>(&this->memoryValue), sizeof(double));

                // Salvo o nome da operacao pendente pra Fabrica saber o que criar
                if (this->hasPendingOperation && this->pendingOperation != nullptr) {
                    std::string opName = this->pendingOperation->getName();
                    size_t nameSize = opName.size();
                    file.write(reinterpret_cast<const char*>(&nameSize), sizeof(size_t));
                    file.write(opName.c_str(), nameSize);
                }
                file.close();
            }
            
            if(this->display) this->display->clear(); // Apago o display
            break;
        }
    }
}

// Faz o calculo pendente (binario)
void CpuFon::calculate() {
    if (!this->hasPendingOperation || !this->pendingOperation) return;

    // Pego os valores double
    double val1 = this->operand1.toDouble();
    double val2 = this->currentOperand.toDouble();
    double result = 0.0;

    // Tento converter pra Binaria
    OperationBinary* binOp = dynamic_cast<OperationBinary*>(this->pendingOperation);

    try {
        if (binOp) {
            result = binOp->calculate(val1, val2); // Calculo x op y
        } else {
            // Fallback pra unaria (raro cair aqui nesse fluxo)
            OperationUnary* unOp = dynamic_cast<OperationUnary*>(this->pendingOperation);
            if (unOp) {
                result = unOp->calculate(val1);
            } else {
                this->reset();
                if(this->display) this->display->setError();
                return;
            }
        }
    } 
    catch (std::exception* e) { // Se der erro (divisao por zero), mostro E
        this->reset();
        if(this->display) this->display->setError();
        delete e; 
        return;
    }
    catch (...) { 
        this->reset();
        if(this->display) this->display->setError();
        return;
    }
    
    // Atualizo o operando com o resultado e mostro
    this->currentOperand.fromDouble(result);
    this->operand1 = this->currentOperand; // Preparo pro proximo calculo em cadeia
    this->updateDisplay();
    this->hasPendingOperation = false;
    this->enteringNumber = false;
    
    this->pendingOperation = nullptr; 
}

// Executa operacoes imediatas (tipo raiz, ln, %)
void CpuFon::executeImmediate(Operation* op) {
    double currentValue = this->currentOperand.toDouble();
    double result = 0.0;

    OperationBinary* binOp = dynamic_cast<OperationBinary*>(op);

    // Se nao for binaria (ou seja, é unaria tipo Raiz ou Ln)
    if (binOp == nullptr) { 
        OperationUnary* unOp = dynamic_cast<OperationUnary*>(op);
        if (!unOp) return; 

        try {
            result = unOp->calculate(currentValue); // Calculo f(x)

            // Valido se deu numero invalido
            if (std::isnan(result) || std::isinf(result)) {
                throw new std::runtime_error("Math Error");
            }
            this->currentOperand.fromDouble(result);
        }
        catch (std::exception* e) {
            this->reset();
            if(this->display) this->display->setError();
            delete e;
            return;
        }
    }
    else {
        // Logica especial pra Porcentagem (que age como binaria dependendo do contexto)
        try {
            // Se ja tem conta pendente (ex: 100 + 10%)
            if (this->hasPendingOperation && this->pendingOperation) {
                double baseValue = this->operand1.toDouble();
                
                // Calculo quanto vale a porcentagem em cima da base
                Division divOp; 
                double factor = divOp.calculate(currentValue, 100.0);

                Multiplication multOp;
                double percentageValue = multOp.calculate(baseValue, factor);

                // Aplico a logica dependendo da operacao pendente (+, -, *, /)
                if (dynamic_cast<Sum*>(this->pendingOperation)) {
                    Sum sumOp;
                    result = sumOp.calculate(baseValue, percentageValue);
                    this->hasPendingOperation = false; 
                    this->currentOperand.fromDouble(result);
                } 
                else if (dynamic_cast<Subtraction*>(this->pendingOperation)) {
                    Subtraction subOp;
                    result = subOp.calculate(baseValue, percentageValue);
                    this->hasPendingOperation = false; 
                    this->currentOperand.fromDouble(result);
                }
                else if (dynamic_cast<Multiplication*>(this->pendingOperation)) {
                    result = percentageValue;
                    this->hasPendingOperation = false; 
                    this->currentOperand.fromDouble(result);
                }
                else if (dynamic_cast<Division*>(this->pendingOperation)) {
                    Division finalDivOp;
                    result = finalDivOp.calculate(baseValue, factor);
                    this->hasPendingOperation = false; 
                    this->currentOperand.fromDouble(result);
                }
                else {
                     result = percentageValue;
                     this->currentOperand.fromDouble(result);
                }
            } 
            else {
                // Se nao tem conta pendente, so converte pra decimal (ex: 50% = 0.5)
                Division divOp;
                result = divOp.calculate(currentValue, 100.0);
                this->currentOperand.fromDouble(result);
            }
        }
        catch (std::exception* e) {
            this->reset();
            if(this->display) this->display->setError();
            delete e;
            return;
        }
    }
    
    this->updateDisplay();
    this->enteringNumber = false; 
}