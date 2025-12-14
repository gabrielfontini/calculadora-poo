#include "KeyOperationFon.hpp" 

// Construtor: chamo o construtor da classe pai (KeyBaseFon) passando o simbolo e guardo a operacao especifica (tipo Soma) nessa variavel local
KeyOperationFon::KeyOperationFon(Operation* operation, Symbol symbol): KeyBaseFon(symbol), operation(operation){}

// Metodo que acontece quando eu aperto a tecla
void KeyOperationFon::press(){
    // Vejo se essa tecla ta conectada num teclado de verdade
    if(this->keyboard){
        // Se tiver, peco pro teclado me dar a CPU e mando a operacao pra ela processar
        this->keyboard->getCpu()->receiveOperation(this->operation);
    }
}

// Metodo caso alguem precise saber qual operacao essa tecla guarda
Operation* KeyOperationFon::getOperation() {
    // Retorno o ponteiro da operacao que eu guardei no construtor
    return this->operation;
}