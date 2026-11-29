#pragma once

#include <random>
#include "util/Cast.hpp"
#include "Globals.hpp"
#include "Scene.hpp"
#include "Sequencer.hpp"
#include "Sprite.hpp"
#include "Variable.hpp"

namespace {
    inline void _renderBubble(RenderedTarget& target) {
        // Stub
    }

    inline void _setCostume(RenderedTarget& target, const Value& requestedCostume, bool optZeroIndex = false) {
        if (requestedCostume.isDouble()) {
            // Numbers are always treated as costume indices
            target.setCostume(requestedCostume.getDouble() - (optZeroIndex ? 0.0 : 1.0));  // Convert 1-based to 0-based
        } else if (requestedCostume.isString()) {
            const std::string& s = requestedCostume.getString();
            // Try by name first
            int costumeNameIndex = -1;
            for (size_t i = 0; i < target.sprite->costumes.size(); ++i) {
                if (target.sprite->costumes[i].name == s) {
                    costumeNameIndex = static_cast<int>(i);
                    break;
                }
            }
            if (costumeNameIndex != -1) {
                target.setCostume(static_cast<double>(costumeNameIndex));
                return;
            }
            // This has got to be the weirdest part of Scratch's code.
            // Literally create a new project and set a variable to "next costume" and have a sprite change it's costume to that variable.
            // It will increment the costume. I'm not even kidding. Literally go do this now.
            if (s == "next costume") {
                target.setCostume(static_cast<double>(target.currentCostume) + 1.0);
            } else if (s == "previous costume") {
                target.setCostume(static_cast<double>(target.currentCostume) - 1.0);
            } else if (!Cast::isWhiteSpace(s) && !std::isnan(Cast::toNumber(requestedCostume))) {
                // Try to parse as a number
                target.setCostume(Cast::toNumber(requestedCostume) - 1.0);  // Convert 1-based to 0-based
            }
        }
    }

    inline void _setBackdrop(RenderedTarget& target, const Value& requestedCostume, bool optZeroIndex = false) {
        if (requestedCostume.isDouble()) {
            // Numbers are always treated as costume indices
            target.setCostume(requestedCostume.getDouble() - (optZeroIndex ? 0.0 : 1.0));  // Convert 1-based to 0-based
        } else if (requestedCostume.isString()) {
            const std::string& s = requestedCostume.getString();
            // Try by name first
            int costumeNameIndex = -1;
            for (size_t i = 0; i < target.sprite->costumes.size(); ++i) {
                if (target.sprite->costumes[i].name == s) {
                    costumeNameIndex = static_cast<int>(i);
                    break;
                }
            }
            if (costumeNameIndex != -1) {
                target.setCostume(static_cast<double>(costumeNameIndex));
                return;
            }
            // Just like my rant in the function above, the same thing applies here.
            // Scratch is so weird.
            if (s == "next backdrop") {
                target.setCostume(static_cast<double>(target.currentCostume) + 1.0);
            } else if (s == "previous backdrop") {
                target.setCostume(static_cast<double>(target.currentCostume) - 1.0);
            } else if (s == "random backdrop") {
                const int numCostumes = static_cast<int>(target.sprite->costumes.size());
                if (numCostumes > 1) {
                    const int costumeToExclude = static_cast<int>(target.currentCostume);
                    // JS has a function for getting a random number with an excluded value, but C++ doesn't so we have our own implementation here
                    static std::mt19937 rng(std::random_device{}());
                    std::uniform_int_distribution<int> dist(0, numCostumes - 2);
                    int randomIndex = dist(rng);
                    if (randomIndex >= costumeToExclude) randomIndex++;
                    target.setCostume(static_cast<double>(randomIndex));
                }
            } else if (!Cast::isWhiteSpace(s) && !std::isnan(Cast::toNumber(requestedCostume))) {
                // Try to parse as a number
                target.setCostume(Cast::toNumber(requestedCostume) - 1.0);  // Convert 1-based to 0-based
            } else {
                return;  // nothing matched, do nothing
            }
            g_sequencer->startHats(HatType::WHEN_BACKDROP_SWITCHES_TO, *g_scene);
        }
    }

    inline double ClampEffect() {
        // Stub
        return 0.0;
    }
}

namespace Looks {
    inline void say(RenderedTarget& target, const Value& message) {
        // Stub
    }

    inline void sayForSecs(RenderedTarget& target, const Value& message, const Value& seconds) {
        // Stub
    }

    inline void think(RenderedTarget& target, const Value& message) {
        // Stub
    }

    inline void thinkForSecs(RenderedTarget& target, const Value& message, const Value& seconds) {
        // Stub
    }

    inline void show(RenderedTarget& target) {
        target.setVisible(true);
        _renderBubble(target);
    }

    inline void hide(RenderedTarget& target) {
        target.setVisible(false);
        _renderBubble(target);
    }

    inline void switchCostume(RenderedTarget& target, const Value& costumeValue) {
        _setCostume(target, costumeValue, false);
    }

    inline void nextCostume(RenderedTarget& target) {
        _setCostume(target, target.currentCostume + 1.0, true);
    }

    inline void switchBackdrop(const Value& costumeValue) {
        if (!g_scene) return;
        RenderedTarget* stage = g_scene->getTargetForStage();
        if (stage) _setBackdrop(*stage, costumeValue, false);
    }

    inline void switchBackdropAndWait(const Value& costumeValue) {
        // Stub
    }

    inline void nextBackdrop() {
        if (!g_scene) return;
        RenderedTarget* stage = g_scene->getTargetForStage();
        if (stage) _setBackdrop(*stage, stage->currentCostume + 1.0, true);
    }

    inline void changeEffect(RenderedTarget& target, const Value& effectName, const Value& effectValue) {
        // Stub
    }

    inline void setEffect(RenderedTarget& target, const Value& effectName, const Value& effectValue) {
        // Stub
    }

    inline void clearEffects(RenderedTarget& target) {
        target.clearEffects();
    }

    inline void changeSize(RenderedTarget& target, const Value& change) {
        target.setSize(target.size + Cast::toNumber(change));
    }

    inline void setSize(RenderedTarget& target, const Value& size) {
        target.setSize(Cast::toNumber(size));
    }

    inline void goToFrontBack(RenderedTarget& target, const std::string& frontBack) {
        if (target.isStage) return;
        if (frontBack == "front") {
            // target.GoToFront();
        } else if (frontBack == "back") {
            // target.GoToBack();
        }
        // Stub
    }

    inline void goToForwardBackwardLayers(RenderedTarget& target, const Value& layers) {
        if (target.isStage) return;
        // Stub
    }

    inline double getSize(const RenderedTarget& target) {
        return std::round(target.size);
    }

    inline Value getBackdropNumberName(const std::string& numberName) {
        RenderedTarget* stage = g_scene->getTargetForStage();
        if (numberName == "number") {
            return static_cast<double>(stage->currentCostume) + 1.0;
        } else {  // Name
            return stage->sprite->costumes[stage->currentCostume].name;
        }
    }

    inline Value getCostumeNumberName(const RenderedTarget& target, const std::string& numberName) {
        if (numberName == "number") {
            return static_cast<double>(target.currentCostume) + 1.0;
        } else {  // Name
            return target.sprite->costumes[target.currentCostume].name;
        }
    }
}