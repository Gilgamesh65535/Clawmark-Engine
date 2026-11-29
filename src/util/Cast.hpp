#pragma once

#include <any>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <list>
#include <string>
#include <variant>
#include "js/JSLib.hpp"
#include "Variable.hpp"

class Cast {
public:
    inline static double toNumber(double value) { return std::isnan(value) ? 0.0 : value; }
    inline static bool toBoolean(double value) { return value != 0.0 && !std::isnan(value); }
    inline static std::string toString(double value) { return std::to_string(value); }

    inline static double toNumber(const Value& value) { return toNumber(value.data); }
    inline static bool toBoolean(const Value& value) { return toBoolean(value.data); }
    inline static std::string toString(const Value& value) { return toString(value.data); }

    inline static double toNumber(const std::any& value) {
        if (value.type() == typeid(double)) {
            const double number = std::any_cast<double>(value);
            if (std::isnan(number)) { return 0.0; }  // Return 0.0 for NaN values
            else { return number; }  // Already a number, return it directly
        } else if (value.type() == typeid(bool)) {
            return std::any_cast<bool>(value) ? 1.0 : 0.0;  // Convert boolean to number
        } else if (value.type() == typeid(std::string)) {
            const double n = JS::Number(std::any_cast<std::string>(value));
            if (std::isnan(n)) { return 0.0; }  // Return 0.0 for NaN values
            else { return n; }  // Already a number, return it directly
        }
        return 0.0;  // Default case, should not happen
    }

    inline static bool toBoolean(const std::any& value) {
        if (value.type() == typeid(bool)) {
            return std::any_cast<bool>(value);
        } else if (value.type() == typeid(std::string)) {
            if (std::any_cast<std::string>(value).empty() ||
                std::any_cast<std::string>(value) == "0" ||
                JS::toLowerCase(std::any_cast<std::string>(value)) == "false") {
                return false;  // Empty string, "0", or "false" is false
            }
            return true;
        }

        return JS::Boolean(value);  // Fallback to JS::Boolean for other types
    }

    inline static std::string toString(const std::any& value) {
        if (value.type() == typeid(std::string)) {
            return std::any_cast<std::string>(value);
        } else if (value.type() == typeid(double)) {
            return std::to_string(std::any_cast<double>(value));
        } else if (value.type() == typeid(bool)) {
            return std::any_cast<bool>(value) ? "true" : "false";
        }
        return "";  // Default case, should not happen
    }

    inline static std::list<double> toRgbColorList(Value value) {
        return {0.0, 0.0, 0.0};  // Stub
    }

    inline static bool isWhiteSpace(const std::string& s) {
        return s.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
    }

    inline static double compare(const Value& v1, const Value& v2) {
        double n1 = JS::Number(v1);
        double n2 = JS::Number(v2);
        if (n1 == 0.0 && Cast::isWhiteSpace(v1.getString())) {
            n1 = std::numeric_limits<double>::quiet_NaN();  // Treat whitespace as NaN for comparison
        } else if (n2 == 0.0 && Cast::isWhiteSpace(v2.getString())) {  // Yes this is also else if in the Scratch VM for some reason
            n2 = std::numeric_limits<double>::quiet_NaN();  // Treat whitespace as NaN for comparison
        }
        if (std::isnan(n1) || std::isnan(n2)) {
            const std::string s1 = JS::toLowerCase(Cast::toString(v1));
            const std::string s2 = JS::toLowerCase(Cast::toString(v2));
            if (s1 < s2) return -1.0;
            else if (s1 > s2) return 1.0;
            else return 0.0;
        }
        if ((std::isinf(n1) && n1 > 0.0) && (std::isinf(n2) && n2 > 0.0) ||
            (std::isinf(n1) && n1 < 0.0) && (std::isinf(n2) && n2 < 0.0)) {
            return 0.0;  // Both are positive or negative infinity, treat as equal
        }
        return n1 - n2;
    }
};