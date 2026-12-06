#pragma once

#include <unordered_map>
#include "Globals.hpp"
#include "HatType.hpp"
#include "Sequencer.hpp"

namespace Event {
    inline void broadcast(const std::string& eventName) {
        Sequencer::startHats(
            HatType::WHEN_BROADCAST_RECEIVED,
            {{"BROADCAST_OPTION", eventName}}
        );
    }
}