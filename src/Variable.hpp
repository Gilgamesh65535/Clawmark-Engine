#pragma once

#include <any>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

class Value {
public:
    std::any data;
    
    Value(double v) : data(v) {}
    Value(const std::string& v) : data(v) {}
    Value(bool v) : data(v) {}
    
    bool isDouble() const { return data.type() == typeid(double); }
    bool isString() const { return data.type() == typeid(std::string); }
    bool isBool() const { return data.type() == typeid(bool); }
    
    double getDouble() const { return std::any_cast<double>(data); }
    std::string getString() const { return std::any_cast<std::string>(data); }
    bool getBool() const { return std::any_cast<bool>(data); }
};

class Variable {
public:
    std::string id;
    std::string name;  // In Scratch, it's saved as a UTF-16 string, but in project.json it's always UTF-8 so we store it as UTF-8 here
    std::string type;  // "" = scalar, "list" = list
    bool isCloud;

    // Only one of these is active at a time depending on `type`
    std::variant<Value, std::vector<Value>> value;

    Variable(std::string id, std::string name, std::string type, bool isCloud)
        : id(std::move(id)), name(std::move(name)), type(type), isCloud(isCloud),
        value(type == "list" 
                ? std::variant<Value, std::vector<Value>>(std::vector<Value>{}) 
                : std::variant<Value, std::vector<Value>>(Value(0.0)))
    {}
};