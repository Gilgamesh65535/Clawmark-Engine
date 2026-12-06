#pragma once

#include <any>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

class Variable {
public:
    std::string id;
    std::string name;  // In Scratch, it's saved as a UTF-16 string, but in project.json it's always UTF-8 so we store it as UTF-8 here
    std::string type;  // "" = scalar, "list" = list
    bool isCloud;

    // Only one of these is active at a time depending on whether the variable is a scalar or a list
    std::variant<std::any, std::vector<std::any>> value;

    Variable(std::string id, std::string name, std::string type, bool isCloud)
        : id(std::move(id)), name(std::move(name)), type(type), isCloud(isCloud),
        value(type == "list" 
                ? std::variant<std::any, std::vector<std::any>>(std::vector<std::any>{}) 
                : std::variant<std::any, std::vector<std::any>>(std::any(0.0)))
    {}
};