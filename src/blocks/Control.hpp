#pragma once

#include "Sequencer.hpp"
#include "util/Cast.hpp"

namespace Control {
    inline void stop(const std::string& stopOption) {
        const std::string option = JS::toLowerCase(stopOption);
        if (option == "all") {
            // Stub: Requires full Sequencer definition to stop all threads
        } else if (option == "other scripts in sprite" || option == "other scripts in stage") {
            // Stub: In a real implementation, this would stop the current script's thread
        } else if (option == "this script") {
            // Stub: In a real implementation, this would stop all other threads for the current sprite
        }
    }

    inline void createClone(RenderedTarget& target, const std::any& cloneOption) {
        std::string cloneOptionStr = Cast::toString(cloneOption);
        RenderedTarget* cloneTarget = nullptr;
        if (cloneOptionStr == "_myself_") {
            cloneTarget = &target;  // Create a clone of the current target
        } else {
            cloneTarget = g_scene->getSpriteTargetByName(cloneOptionStr);
        }

        if (!cloneTarget) return;

        RenderedTarget* newClone = cloneTarget->makeClone();  // Create a new clone of the target
        if (newClone) {
            newClone->goBehindOther(cloneTarget);  // Position the new clone behind the original target
            Sequencer::startHats(HatType::WHEN_START_AS_CLONE, {}, newClone);
        }
    }

    inline void deleteClone(RenderedTarget& target) {
        if (target.isOriginal) return;  // Can't delete original
        target.dispose();
    }
}