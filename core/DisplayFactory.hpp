#pragma once
#include "Calculator.hpp"

#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <functional>

/* Design Patterns - AbstractFactory */
// USAGE: 
// Auto:
// static DisplayRegister<LucioDisplay> displayRegisterLucio("LucioDisplay");
//
// Manual:
//     DisplayFactory::registerType("LucioDisplay", [] { return std::make_unique<LucioDisplay>(); });


class DisplayFactory {
public:
    // Factory function type: returns a unique_ptr to the base class.
    using FactoryFunc = std::function<std::unique_ptr<Display>()>;

    // Static method to register a new Display type.
    static void registerType(const std::string& name, FactoryFunc func) {
        getRegistry()[name] = std::move(func);
    }

    // Static method to create an Display.
    static std::unique_ptr<Display> create(const std::string& name) {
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
class DisplayRegister {
public:
    // The constructor registers the derived class with the factory.
    DisplayRegister(const std::string& name) {
        DisplayFactory::registerType(name, [] {
            return std::make_unique<T>();
        });
    }
};


