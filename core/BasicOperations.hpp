#pragma once
#include "Calculator.hpp"

class Sum : public OperationBinary
{
public:
    MACRO_OPERATION_GET_NAME(Sum)
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        return operand1 + operand2;
    }

    Type getType() override { return Operation::LAZY; }
};

class Subtraction : public OperationBinary
{
public:
    MACRO_OPERATION_GET_NAME(Subtraction)
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        return operand1 - operand2;
    }

    Type getType() override { return Operation::LAZY; }
};

class Multiplication : public OperationBinary
{
public:
    MACRO_OPERATION_GET_NAME(Multiplication)
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        return operand1 * operand2;
    }

    Type getType() { return Operation::LAZY; }
};

class Division : public OperationBinaryValidatable
{
public:
    MACRO_OPERATION_GET_NAME(Division)
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
       if(!this->validade(operand1, operand2)) throw new std::runtime_error("Valores inválidos!");
        return operand1 / operand2;
    }

    bool validade(double value1, double value2) override
    {
        return value2 != 0;
    }

    Type getType() override { return Operation::LAZY; }
};

class Percentage : public OperationBinary
{
public:
    MACRO_OPERATION_GET_NAME(Percentage)
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        return operand1 / operand2;
    }

    Type getType() override { return Operation::EARLY; }
};

#include <cmath>
class SquareRoot : public OperationUnaryValidatable
{
public:
    MACRO_OPERATION_GET_NAME(SquareRoot)
    double calculate(double operand) override
    {
        return std::sqrt(operand);
    }

    bool validade(double value) override
    {
        return value >= 0;
    }

    Type getType() override { return Operation::EARLY; }
};

class Exponentiation : public OperationBinary
{
public:
    MACRO_OPERATION_GET_NAME(Exponentiation)
    
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        return std::pow(operand1, operand2);
    }

    Type getType() override { return Operation::LAZY; }
};

class NaturalLogarithm : public OperationUnaryValidatable
{
public:
    MACRO_OPERATION_GET_NAME(NaturalLogarithm)
    
    double calculate(double operand) override
    {
        if(!this->validade(operand)) throw new std::runtime_error("Valores inválidos!");
        return std::log(operand);
    }

    bool validade(double value) override
    {
        return value > 0;
    }

    Type getType() override { return Operation::EARLY; }
};

class NthRoot : public OperationBinaryValidatable
{
public:
    MACRO_OPERATION_GET_NAME(NthRoot)
    
    double calculate(double operand1, double operand2, Operation *operation = nullptr) override
    {
        if(!this->validade(operand1, operand2)) throw new std::runtime_error("Valores inválidos!");
        
        return std::pow(operand1, 1.0 / operand2);
    }

    bool validade(double value1, double value2) override
    {
        return value2 != 0;
    }

    Type getType() override { return Operation::LAZY; }
};
