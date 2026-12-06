#include "Sequencer.hpp"

#include <algorithm>
#include <chrono>
#include "Globals.hpp"
#include "js/JSLib.hpp"

extern Scene* g_scene;

std::vector<std::unique_ptr<Thread>> threads;

namespace Sequencer {
    void stepAllThreads(double dt) {
        // Wait timers tick once per FRAME, not once per pass
        for (auto& t : threads)
            if (t->waitTimer > 0.0) t->waitTimer = std::max(0.0, t->waitTimer - dt);

        const auto start = std::chrono::steady_clock::now();
        auto elapsed = [&] {
            return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        };

        size_t numActive = SIZE_MAX;
        bool ranFirstTick = false;

        while (!threads.empty() &&
            numActive > 0 &&
            elapsed() < WORK_TIME &&
            ( // g_turboMode ||
            !g_redrawRequested )) {

            numActive = 0;
            bool stopped = false;

            // Index loop: scripts can call startHats(), which push_back()s
            for (size_t i = 0; i < threads.size(); i++) {
                Thread& t = *threads[i];  // Thread objects are heap-allocated, so this stays valid

                if (t.isKilled || t.status == ThreadStatus::DONE) { stopped = true; continue; }

                // Clear last frame's YIELD_TICK on the first pass only
                if (t.status == ThreadStatus::YIELD_TICK && !ranFirstTick)
                    t.status = ThreadStatus::RUNNING;

                if (t.status == ThreadStatus::RUNNING || t.status == ThreadStatus::YIELD)
                    t.status = t.script(t);

                // YIELD = "step me again next pass", so it still counts as active
                if (t.status == ThreadStatus::RUNNING || t.status == ThreadStatus::YIELD) numActive++;
                if (t.isKilled || t.status == ThreadStatus::DONE) stopped = true;
            }
            ranFirstTick = true;

            if (stopped) {
                threads.erase(std::remove_if(threads.begin(), threads.end(),
                    [](const std::unique_ptr<Thread>& t) {
                        return t->isKilled || t->status == ThreadStatus::DONE;
                    }), threads.end());
            }
        }
    }

    inline void stepThread(Thread& thread) {
        thread.status = thread.script(thread);  // Execute the script function and update the status
    }

    void startHats(HatType requestedHatOpcode,
                const std::unordered_map<std::string, std::string>& optMatchFields,
                RenderedTarget* optTarget) {
        auto it = g_scene->hatScripts.find(requestedHatOpcode);
        if (it == g_scene->hatScripts.end()) return;  // No hats of this type registered

        for (const auto& hatScript : it->second) {
            Sprite* owner = hatScript.target->sprite;  // Scripts belong to the sprite
            if (!owner) continue;

            // Check if the match fields match (moved up: it depends on the script, not the clone)
            bool matched = true;
            for (const auto& [field, value] : optMatchFields) {
                auto fieldIt = hatScript.matchFields.find(field);
                if (fieldIt == hatScript.matchFields.end() ||
                    JS::toLowerCase(fieldIt->second) != JS::toLowerCase(value)) {
                    matched = false;
                    break;
                }
            }
            if (!matched) continue;

            // One thread per live instance (the original and every clone)
            for (const auto& clonePtr : owner->clones) {
                RenderedTarget* t = clonePtr.get();

                // If optTarget is specified, only run hats for that target
                if (optTarget && t != optTarget) continue;  // Compares the clone, not the script's target

                if (hatRestartsThreads(requestedHatOpcode)) {
                    // Kill any existing threads for this hat on this target
                    for (auto& thread : threads) {
                        if (thread->target == t && thread->scriptId == hatScript.id) {
                            thread->isKilled = true;
                        }
                    }
                }

                // Start a new thread
                auto newThread = std::make_unique<Thread>();
                newThread->hatType = requestedHatOpcode;
                newThread->target = t;               // CHANGED: the instance, not hatScript.target
                newThread->script = hatScript.script;
                newThread->scriptId = hatScript.id;  // NEW
                threads.push_back(std::move(newThread));
            }
        }
    }


    /*
        auto it = g_scene->hatScripts.find(requestedHatOpcode);
        if (it != g_scene->hatScripts.end()) {
            // If the hat type restarts threads, kill all existing threads of that type
            if (hatRestartsThreads(requestedHatOpcode)) {
                for (auto& thread : threads) {
                    if (thread->hatType == requestedHatOpcode) {
                        thread->isKilled = true;
                    }
                }
            }
            for (const auto& hatScript : it->second) {
                auto newThread = std::make_unique<Thread>();
                newThread->hatType = requestedHatOpcode;
                newThread->target = hatScript.target;
                newThread->script = hatScript.script;
                threads.push_back(std::move(newThread));
            }
        }
    }
        */
}