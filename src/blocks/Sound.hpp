#pragma once

#include "Sprite.hpp"
#include "Variable.hpp"

namespace Sound {
    inline void playSound(RenderedTarget& target, const Value& sound) {
        // Stub
    }

    inline double playSoundAndWait(RenderedTarget& target, const Value& sound) {
        return 0.0;  // Stub
    }

    inline void stopAllSounds(RenderedTarget& target) {
        // Stub
    }

    inline void setEffect(RenderedTarget& target, const Value& effect, const Value& effectValue) {
        // Stub
        // Returns a promise for a yield thing, not sure how that works yet
    }

    inline void changeEffect(RenderedTarget& target, const Value& effect, const Value& effectValue) {
        // Stub
        // Returns a promise for a yield thing, not sure how that works yet
    }

    inline void clearEffects(RenderedTarget& target) {
        // Stub
    }

    inline void setVolume(RenderedTarget& target, const Value& volume) {
        // Stub
    }

    inline void changeVolume(RenderedTarget& target, const Value& volume) {
        // Stub
    }

    inline double getVolume(const RenderedTarget& target) {
        return target.volume;
    }
}