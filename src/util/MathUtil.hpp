#pragma once

#include <cmath>
#include "js/JSLib.hpp"

class MathUtil {
public:
    inline static double tan(double angle) {
        angle = std::fmod(angle, 360.0);  // Normalize angle to [0, 360)
        if (angle == 90.0 || angle == -270.0) {
            return std::numeric_limits<double>::infinity();
        }
        if (angle == 270.0 || angle == -90.0) {
            return -std::numeric_limits<double>::infinity();
        }
        return JS::toFixed(std::tan(angle * M_PI / 180.0), 10);
    }
};