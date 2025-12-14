# Calculadora POO (CpuFon)

Uma calculadora robusta e extensível desenvolvida em C++17, focada na aplicação sólida de conceitos de Orientação a Objetos e Padrões de Projeto.

## 🚀 Funcionalidades

* **Operações Básicas:** Soma, Subtração, Multiplicação, Divisão.
* **Operações Avançadas:** Porcentagem, Raiz Quadrada, Exponenciação ($x^y$), Logaritmo Natural ($ln$), Raiz N-ésima ($\sqrt[y]{x}$).
* **Memória:** Funções de M+, M-, MRC.
* **Persistência:** Salva o estado atual (display e operações pendentes) ao desligar e recupera ao iniciar.
* **Interface:** Display simulado em ASCII Art com suporte a múltiplos estilos.

## 🛠️ Tecnologias e Padrões

* **Linguagem:** C++17
* **Arquitetura:** Separação clara entre Core (Lógica), UI (Teclado/Display) e Hardware simulado (CPU).
* **Design Patterns:**
    * **Abstract Factory:** Para criação dinâmica de operações e displays.
    * **Strategy/Command:** Cada operação matemática é uma classe própria, facilitando a extensão.
    * **Singleton:** Gerenciamento único das fábricas de operações.
* **Testes:** Cobertura de testes unitários utilizando o framework Catch2.

## 📦 Como rodar

1.  Clone o repositório.
2.  Compile o projeto:
    ```bash
    g++ -std=c++17 -Icore main.cpp CpuFon.cpp KeyboardFon.cpp KeyBaseFon.cpp KeyDigitFon.cpp KeyOperationFon.cpp KeyControlFon.cpp DisplayFon.cpp core/*.cpp -o calculadora.exe
    ```
3.  Execute:
    ```bash
    ./calculadora.exe
    ```