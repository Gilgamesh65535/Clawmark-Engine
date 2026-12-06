#pragma once

#include <chrono>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <unordered_map>
#include <string>

#include "Asset.hpp"

#include "../IPlatform.hpp"

class SDLPlatform : public IPlatform {
public:
    bool initialize() override;
    void shutdown() override;

    double getDeltaTime() const override;

    bool loadAllAssets(Scene& scene) override;

    void pollEvents() override;
    bool shouldClose() const override;

    // TEMPORARY: Super simple sound player that is probably not how Scratch actually does it, but it's a start
    void platformPlaySound(const std::string& soundName) override;

    double getMouseX() override;
    double getMouseY() override;
    bool getMouseDown() override;
    bool getKeyPressed(const std::string& key) override;
    std::chrono::system_clock::time_point getCurrentDateTime() override;

    void beginFrame() override;
    void renderScene(const Scene& scene) override;
    void endFrame() override;

private:
    bool should_close = false;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    Uint64 frameStart = 0;
    double targetFrameTime = 1.0 / 30.0;
    std::unordered_map<std::string, SDL_Texture*> textures;
    std::unordered_map<std::string, Mix_Chunk*> sounds;

    // Cache for rasterized SVG textures
    std::unordered_map<std::string, SDL_Texture*> svgTextures;
    SDL_Texture* getSvgTexture(const CostumeAsset& costume, double sizeScale);
};