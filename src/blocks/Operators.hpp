#pragma once

#include "util/Cast.hpp"

namespace Operators {
    inline double add(const Value& num1, const Value& num2) {
        return Cast::toNumber(num1) + Cast::toNumber(num2);
    }

    inline double subtract(const Value& num1, const Value& num2) {
        return Cast::toNumber(num1) - Cast::toNumber(num2);
    }

    inline double multiply(const Value& num1, const Value& num2) {
        return Cast::toNumber(num1) * Cast::toNumber(num2);
    }

    inline double divide(const Value& num1, const Value& num2) {
        return Cast::toNumber(num1) / Cast::toNumber(num2);
    }

    inline bool lt(const Value& operand1, const Value& operand2) {
        return Cast::compare(operand1, operand2) < 0;
    }

    inline bool equals(const Value& operand1, const Value& operand2) {
        return Cast::compare(operand1, operand2) == 0;
    }

    inline bool gt(const Value& operand1, const Value& operand2) {
        return Cast::compare(operand1, operand2) > 0;
    }

    inline bool and_(const Value& operand1, const Value& operand2) {
        return Cast::toBoolean(operand1) && Cast::toBoolean(operand2);
    }

    inline bool or_(const Value& operand1, const Value& operand2) {
        return Cast::toBoolean(operand1) || Cast::toBoolean(operand2);
    }

    inline bool not_(const Value& operand) {
        return !Cast::toBoolean(operand);
    }
}