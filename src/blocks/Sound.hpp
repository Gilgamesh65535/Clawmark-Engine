#pragma once

#include "Sprite.hpp"
#include "Variable.hpp"
#include "Globals.hpp"

#include "platform/IPlatform.hpp"

namespace {
    inline void _playSound(const std::any& soundMenu, const bool storeWaiting) {
        return;  // Stub
    }

    inline void _getSoundIndex(const std::string& soundMenu) {
        const int len = 0;
    }
}

namespace Sound {
    inline void playSound(RenderedTarget& target, const std::any& sound) {
        if (!target.sprite) return;
        const std::string name = Cast::toString(sound);
        for (const auto& s : target.sprite->sounds) {
            if (s.name == name) {
                g_platform->platformPlaySound(s.assetId);
                return;
            }
        }
        // Scratch also accepts a 1-based number here, and silently does nothing if the name doesn't exist
    }

    inline double playSoundAndWait(RenderedTarget& target, const std::any& sound) {
        return 0.0;  // Stub
    }

    inline void stopAllSounds(RenderedTarget& target) {
        // Stub
    }

    inline void setEffect(RenderedTarget& target, const std::any& effect, const std::any& effectValue) {
        // Stub
        // Returns a promise for a yield thing, not sure how that works yet
    }

    inline void changeEffect(RenderedTarget& target, const std::any& effect, const std::any& effectValue) {
        // Stub
        // Returns a promise for a yield thing, not sure how that works yet
    }

    inline void clearEffects(RenderedTarget& target) {
        // Stub
    }

    inline void setVolume(RenderedTarget& target, const std::any& volume) {
        // Stub
    }

    inline void changeVolume(RenderedTarget& target, const std::any& volume) {
        // Stub
    }

    inline double getVolume(const RenderedTarget& target) {
        return target.volume;
    }
}