#pragma once
#include "Calculator.hpp"
#include "BasicOperations.hpp"

#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <functional>

/* Design Patterns - AbstractFactory */
// USAGE: 
// Auto:
// static OperationRegister<Sum> operationRegisterSum();
//
// Manual:
//     OperationFactory::registerType([] { return std::make_unique<Sum>(); });


class OperationFactory {
public:
    // Factory function type: returns a unique_ptr to the base class.
    using FactoryFunc = std::function<std::unique_ptr<Operation>()>;

    // Static method to register a new Operation type.
    static void registerType(FactoryFunc func) {
        std::unique_ptr<Operation> operation = func();
        getRegistry()[operation->getName()] = std::move(func);
    }

    // Static method to create an Operation.
    static std::unique_ptr<Operation> create(const std::string& name) {
        auto& registry = getRegistry();
        if (auto it = registry.find(name); it != registry.end()) {
            return it->second();
        }
        return nullptr; // Return null if type is not registered.
    }

private:
    // Singleton pattern to get the static registry map.
    static std::map<std::string, FactoryFunc>& getRegistry() {
        static std::map<std::string, FactoryFunc> registry;
        return registry;
    }
};

// Helper template to automatically register a derived class.
template <typename T>
class OperationRegister {
public:
    // The constructor registers the derived class with the factory.
    OperationRegister() {
        OperationFactory::registerType([] {
            return std::make_unique<T>();
        });
    }
};

/* Auto register basic operations */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"

static OperationRegister<Sum> operationRegisterSum;
static OperationRegister<Subtraction> operationRegisterSubtraction;
static OperationRegister<Multiplication> operationRegisterMultiplication;
static OperationRegister<Division> operationRegisterDivision;
static OperationRegister<Percentage> operationRegisterPercentage;
static OperationRegister<SquareRoot> operationRegisterSquareRoot;
static OperationRegister<Exponentiation> operationRegisterExponentiation;
static OperationRegister<NaturalLogarithm> operationRegisterNaturalLogarithm;
static OperationRegister<NthRoot> operationRegisterNthRoot;

#pragma GCC diagnostic pop
