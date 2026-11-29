#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "SDLPlatform.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Scene.hpp"
#include "Sprite.hpp"

static Uint64 lastFrameTime = 0;

double SDLPlatform::getDeltaTime() const {
    Uint64 currentFrameTime = SDL_GetPerformanceCounter();
    double deltaTime = (double)(currentFrameTime - lastFrameTime) / SDL_GetPerformanceFrequency();
    lastFrameTime = currentFrameTime;
    return deltaTime;
}

bool SDLPlatform::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        return false;
    }
    
    // Initialize SDL_image for PNG and JPG support
    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    int imgResult = IMG_Init(imgFlags);
    if ((imgResult & imgFlags) != imgFlags) {
        return false;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");  // Makes the rendering look fancier (anti-aliasing)

    // Create a window
    window = SDL_CreateWindow("Scratch", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 480, 360, SDL_WINDOW_SHOWN);
    if (!window) {
        return false;
    }

    // Create a renderer with hardware acceleration and vsync
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  // White background, just like Scratch

    lastFrameTime = SDL_GetPerformanceCounter();  // So the first call to GetDeltaTime() returns a reasonable value

    return true;
}

void SDLPlatform::shutdown() {
    if (renderer) {  // Stop renderer
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window) {  // Stop window
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    for (auto& [name, tex] : textures) {  // Free all textures
        SDL_DestroyTexture(tex);
    }
    textures.clear();

    SDL_Quit();
}

bool SDLPlatform::loadAllAssets(Scene& scene) {
    // Check if ./assets exists
    if (!std::filesystem::exists("assets") || !std::filesystem::is_directory("assets")) {
        return true;  // No assets directory found, but this isn't a fatal error, just means no assets to load
    }

    // Get a list of everything in ./assets
    std::vector<std::string> assetFiles;
    for (const auto& entry : std::filesystem::directory_iterator("assets")) {
        if (entry.is_regular_file()) {
            assetFiles.push_back(entry.path().string());
        }
    }

    // Image and sound formats accepted by Scratch; TODO: Verify which formats are actually accepted by Scratch
    const std::vector<std::string> IMAGE_FORMATS = { ".png", ".jpg", ".svg" };
    const std::vector<std::string> SOUND_FORMATS = { ".wav", ".mp3" };

    // Load each asset file into memory, sorting images into VRAM and sounds into RAM
    for (const auto& file : assetFiles) {
        if (std::find(IMAGE_FORMATS.begin(), IMAGE_FORMATS.end(), std::filesystem::path(file).extension().string()) != IMAGE_FORMATS.end()) {
            // Load image into VRAM
            SDL_Surface* surface = IMG_Load(file.c_str());
            if (!surface) return false;  // Failed to load image
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_FreeSurface(surface);
            if (!texture) return false;
            // Store it by filename
            std::string name = std::filesystem::path(file).stem().string(); // "cat" from "assets/cat.png"
            textures[name] = texture;
            // Store the width and height of the texture
            int w, h;
            SDL_QueryTexture(texture, NULL, NULL, &w, &h);
            // Find matching costume and store dimensions
            for (auto& spritePtr : scene.sprites) {
                for (auto& costume : spritePtr->costumes) {
                    if (costume.assetId == name) {
                        costume.width = static_cast<uint32_t>(w);
                        costume.height = static_cast<uint32_t>(h);
                    }
                }
            }
        }
    }

    return true;
}

void SDLPlatform::pollEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            should_close = true;
    }
}

bool SDLPlatform::shouldClose() const {
    return should_close;
}

double SDLPlatform::getMouseX() {
    // Gets the distance from the center of the stage, +x is right, -x is left
    int x, y;
    SDL_GetMouseState(&x, &y);
    return static_cast<double>(x - 240);  // Center of stage is (240, 180)
}

double SDLPlatform::getMouseY() {
    // Gets the distance from the center of the stage, +y is up, -y is down
    int x, y;
    SDL_GetMouseState(&x, &y);
    return static_cast<double>(180 - y);  // Center of stage is (240, 180)
}

bool SDLPlatform::getMouseDown() {
    const Uint32 buttons = SDL_GetMouseState(nullptr, nullptr);
    return (buttons & (SDL_BUTTON_LMASK | SDL_BUTTON_RMASK)) != 0;
}

bool SDLPlatform::getKeyPressed(const std::string& key) {
    const Uint8* state = SDL_GetKeyboardState(nullptr);
    SDL_Scancode scancode = SDL_GetScancodeFromName(key.c_str());
    if (scancode == SDL_SCANCODE_UNKNOWN) {
        return false;  // Key not recognized
    }
    return state[scancode] != 0;
}

std::chrono::system_clock::time_point SDLPlatform::getCurrentDateTime() {
    return std::chrono::system_clock::now();
}

void SDLPlatform::beginFrame() {
    frameStart = SDL_GetPerformanceCounter();
    SDL_RenderClear(renderer);
}

void SDLPlatform::renderScene(const Scene& scene) {
    for (const auto& spritePtr : scene.sprites) {
        const Sprite& sprite = *spritePtr;
        for (const auto& clonePtr : sprite.clones) {
            const RenderedTarget& clone = *clonePtr;

            if (!clone.visible) continue;  // Skip invisible clones

            // Get the current costume for this clone
            if (clone.currentCostume >= clone.sprite->costumes.size()) continue;  // Invalid costume index
            const CostumeAsset& costume = clone.sprite->costumes[clone.currentCostume];

            // Find the texture for this costume
            std::string textureName = std::string(costume.assetId.begin(), costume.assetId.end());
            auto it = textures.find(textureName);
            if (it == textures.end()) continue;  // Texture not found
            SDL_Texture* texture = it->second;

            // Calculate the position and size to render the texture
            int texW, texH;
            SDL_QueryTexture(texture, NULL, NULL, &texW, &texH);

            // Adjust for bitmap resolution and clone size
            SDL_Rect destRect;
            uint8_t bitmapResolution = costume.bitmapResolution;
            destRect.w = static_cast<int>(texW * (clone.size / 100.0) / bitmapResolution);
            destRect.h = static_cast<int>(texH * (clone.size / 100.0) / bitmapResolution);
            // destRect.x = static_cast<int>(240 + clone.x - destRect.w / 2);  // Center of stage is (240, 180)
            // destRect.y = static_cast<int>(180 - clone.y - destRect.h / 2);  // Invert y-axis
            destRect.x = static_cast<int>(240 + clone.x - (costume.rotationCenterX * clone.size / 100.0 / bitmapResolution));
            destRect.y = static_cast<int>(180 - clone.y - (costume.rotationCenterY * clone.size / 100.0 / bitmapResolution));

            // Handle angles and flipping
            double angle = 0.0;
            bool flipHorizontal = false;
            if (clone.rotationStyle == RotationStyle::ALL_AROUND) {
                angle = clone.direction - 90.0;  // Convert Scratch direction to SDL angle
            } else if (clone.rotationStyle == RotationStyle::LEFT_RIGHT) {
                angle = 0.0;
                flipHorizontal = (clone.direction < 0.0); // Scratch: negative = left
            }

            // Render the sprite
            // TODO: For SVGs, I think the GPU is rasterizing them only once ahead of time, it'd look much better to rerasterize when the size or rotation changes
            SDL_RenderCopyEx(
                renderer,
                texture,
                NULL,
                &destRect,
                angle,
                NULL,
                flipHorizontal ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE
            );
        }
    }
}

void SDLPlatform::endFrame() {
    SDL_RenderPresent(renderer);

    // Check how long the frame took
    Uint64 frameEnd = SDL_GetPerformanceCounter();
    double frameTime = (double)(frameEnd - frameStart) / SDL_GetPerformanceFrequency();

    // If the frame took less time than the target, sleep for the remaining time
    if (frameTime < targetFrameTime) {
        double remaining = targetFrameTime - frameTime;
        SDL_Delay((Uint32)(remaining * 1000.0));
    }
}