#pragma once

enum Digit{ ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};

enum Control{ ON_CLEAR_ERROR, OFF, MEMORY_READ_CLEAR, MEMORY_SUM, MEMORY_SUBTRACTION, EQUAL, DECIMAL_SEPARATOR};

enum Signal{POSITIVE, NEGATIVE};

typedef const char * Symbol;

#include <string>
class Operation
{
public:
    enum Type{LAZY, EARLY};

    virtual Type getType() = 0;
    virtual const char* getName() = 0;
  };

#define MACRO_OPERATION_GET_NAME(name) const char* getName() { return #name; }

class OperationUnary: virtual public Operation
{
public:
    virtual double calculate(double) = 0;
};

class OperationBinary: virtual public Operation
{
public:
    virtual double calculate(double, double, Operation* operation=nullptr) = 0;
};

class OperationUnaryValidatable: virtual public OperationUnary
{
public:
    virtual bool validade(double) = 0;
};

class OperationBinaryValidatable: virtual public OperationBinary
{
public:
    virtual bool validade(double, double) = 0;
};

class Display{
  public:
    static const unsigned char MAX_DIGITS = 8;

    virtual void addDigit(Digit) = 0;
    virtual void setDecimalSeparator() = 0;

    virtual void clear() = 0;

    virtual void setMemory() = 0;
    virtual void setSignal(Signal) = 0;
    virtual void setError() = 0;
};

class Key;
class Cpu;

class Keyboard{
  public:
    virtual void setCpu(Cpu*) = 0;
    virtual Cpu* getCpu() = 0;

    virtual Key* findKey(Symbol) = 0;

    virtual void receiveDigit(Digit) = 0;
    virtual void receiveOperation(Operation*) = 0;
    virtual void receiveControl(Control) = 0;
};

class Key{
  public:
    virtual void setKeyboard(Keyboard*) = 0;
    virtual Keyboard* getKeyboard() = 0;

    virtual Symbol getSymbol() = 0;

    virtual void press() = 0;
};

class KeyDigit: public virtual Key{
    virtual Digit getDigit() = 0;
};

class KeyOperation: public virtual Key{
    virtual Operation* getOperation() = 0;
};

class KeyControl: public virtual Key{
    virtual Control getControl() = 0;
};

class Cpu{
  public:
    virtual void receiveDigit(Digit) = 0;
    virtual void receiveOperation(Operation*) = 0;
    virtual void receiveControl(Control) = 0;

    virtual void setDisplay(Display*) = 0;
    virtual Display* getDisplay() = 0;
};

class Calculator{
  public:
    virtual Display* getDisplay() = 0;
    virtual void setDisplay(Display*) = 0;
    virtual Cpu* getCpu() = 0;
    virtual void setCpu(Cpu*) = 0;
    virtual Keyboard* getKeyboard() = 0;
    virtual void setKeyboard(Keyboard*) = 0;
};
