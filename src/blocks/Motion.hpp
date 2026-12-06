#pragma once

#include <cmath>
#include "util/Cast.hpp"
#include "Globals.hpp"
#include "Sprite.hpp"

namespace {
    inline double limitPrecision(double coordinate) {
        const double rounded = std::round(coordinate);
        const double delta = coordinate - rounded;
        return (std::abs(delta) < 1e-9) ? rounded : coordinate;
    }
}

namespace Motion {
    inline void moveSteps(RenderedTarget& target, const std::any& steps) {
        // Convert Scratch direction to radians
        const double angleRad = (target.direction - 90.0) * (M_PI / 180.0);
        const double stepCount = Cast::toNumber(steps);
        target.setXY(target.x + stepCount * std::cos(angleRad),
                    target.y + stepCount * std::sin(angleRad));
    }

    inline void goToXY(RenderedTarget& target, const std::any& x, const std::any& y) {
        target.setXY(Cast::toNumber(x), Cast::toNumber(y));
    }

    inline void getTargetXY(const std::any& targetName) {
        // Stub
    }

    inline void goTo(RenderedTarget& target, const std::any& targetName) {
        // Stub
    }

    inline void turnRight(RenderedTarget& target, const std::any& degrees) {
        target.setDirection(target.direction + Cast::toNumber(degrees));
    }

    inline void turnLeft(RenderedTarget& target, const std::any& degrees) {
        target.setDirection(target.direction - Cast::toNumber(degrees));
    }

    inline void pointInDirection(RenderedTarget& target, const std::any& direction) {
        target.setDirection(Cast::toNumber(direction));
    }

    inline void pointTowards(RenderedTarget& target, const std::any& targetName) {
        if (targetName.type() != typeid(std::string)) return;

        const std::string& name = Cast::toString(targetName);
        if (name == "_mouse_") {
            // Stub: Get mouse position from platform
            return;
        } else if (name == "_random_") {
            const double randomDirection = std::round(static_cast<double>(rand()) / RAND_MAX * 360.0) - 180.0;
            target.setDirection(randomDirection);
            return;
        } else {
            // Stub
        }
    }

    inline void glide(RenderedTarget& target, const std::any& seconds, const std::any& x, const std::any& y) {
        // Stub
    }

    inline void glideTo(RenderedTarget& target, const std::any& seconds, const std::any& targetName) {
        // Stub
    }

    inline void setRotationStyle(RenderedTarget& target, const RotationStyle style) {
        if (target.visible) g_redrawRequested = true;
        target.rotationStyle = style;
    }

    inline void changeX(RenderedTarget& target, const std::any& dx) {
        target.setXY(target.x + Cast::toNumber(dx), target.y);
    }

    inline void setX(RenderedTarget& target, const std::any& x) {
        target.setXY(Cast::toNumber(x), target.y);
    }

    inline void changeY(RenderedTarget& target, const std::any& dy) {
        target.setXY(target.x, target.y + Cast::toNumber(dy));
    }

    inline void setY(RenderedTarget& target, const std::any& y) {
        target.setXY(target.x, Cast::toNumber(y));
    }

    inline double getX(const RenderedTarget& target) {
        return limitPrecision(target.x);
    }

    inline double getY(const RenderedTarget& target) {
        return limitPrecision(target.y);
    }

    inline double getDirection(const RenderedTarget& target) {
        return target.direction;
    }
}