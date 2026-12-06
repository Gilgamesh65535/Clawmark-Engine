#pragma once

#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

#include "HatType.hpp"
#include "Sprite.hpp"
#include "Thread.hpp"

struct HatScript {
    std::function<ThreadStatus(Thread&)> script;
    RenderedTarget* target;
    std::unordered_map<std::string, std::string> matchFields;
    int id = -1;
};

class Scene {
public:
    std::vector<std::unique_ptr<Sprite>> sprites;
    std::unordered_map<HatType, std::vector<HatScript>> hatScripts;

    int nextScriptId = 0;

    void addSprite(std::unique_ptr<Sprite> sprite);
    void registerHat(HatType type, HatScript hat, const std::unordered_map<std::string, std::string>& matchFields = {});

    // Functions used by blocks
    RenderedTarget* getSpriteTargetByName(const std::string& name);
    RenderedTarget* getTargetForStage();
    double moveLayerOrder(RenderedTarget& target, double delta);  // setDrawableOrder and setExecutePosition in Scratch; they're funtionally the same and are merged in Clawmark
    bool clonesAvailable();
};