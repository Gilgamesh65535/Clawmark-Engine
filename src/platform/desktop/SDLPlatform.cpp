#include "SDLPlatform.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "render/SvgRasterizer.hpp"
#include "Runtime.hpp"
#include "Sprite.hpp"

static Uint64 lastFrameTime = 0;

SDL_Texture* SDLPlatform::getSvgTexture(const CostumeAsset& c, double sizeScale) {
    const double qs = SvgRasterizer::quantizeScale(sizeScale);
    const int w = static_cast<int>(std::lround(c.width * qs));
    const int h = static_cast<int>(std::lround(c.height * qs));
    const std::string key = c.assetId + "@" + std::to_string(w) + "x" + std::to_string(h);

    auto cached = svgTextures.find(key);
    if (cached != svgTextures.end()) return cached->second;

    RasterImage img;
    if (!SvgRasterizer::rasterize(c.assetId, w, h, img)) return nullptr;

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormatFrom(
        img.rgba.data(), img.width, img.height, 32, img.width * 4, SDL_PIXELFORMAT_RGBA32);
    if (!surface) return nullptr;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);  // Copies the pixels
    SDL_FreeSurface(surface);

    svgTextures[key] = tex;  // TODO: Eviction
    return tex;
}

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

    // Initialize SDL_mixer for sound support
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        return false;
    }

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

    for (auto& [k, t] : svgTextures) SDL_DestroyTexture(t);  // Free all cached SVG textures
    svgTextures.clear();
    SvgRasterizer::clear();

    for (auto& [name, tex] : textures) {  // Free all textures
        SDL_DestroyTexture(tex);
    }
    textures.clear();

    for (auto& [name, chunk] : sounds) {  // Free all sounds
        Mix_FreeChunk(chunk);
    }
    sounds.clear();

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
    const std::vector<std::string> IMAGE_FORMATS = { ".png", ".jpg" };
    const std::vector<std::string> SOUND_FORMATS = { ".wav", ".mp3" };

    // Load each asset file into memory, sorting images into VRAM and sounds into RAM
    for (const auto& file : assetFiles) {
        if (std::filesystem::path(file).extension() == ".svg") {
            const std::string name = std::filesystem::path(file).stem().string();
            SvgRasterizer::SvgInfo info;
            if (!SvgRasterizer::loadFile(name, file, info)) continue;
            for (auto& spritePtr : scene.sprites)
                for (auto& costume : spritePtr->costumes)
                    if (costume.assetId == name) {
                        costume.width  = info.width;
                        costume.height = info.height;
                        // rotationCenter is stored in the SVG's own coordinates, make it relative to the rendered image
                        costume.rotationCenterX = (costume.rotationCenterX - info.viewBoxX) * info.scale;
                        costume.rotationCenterY = (costume.rotationCenterY - info.viewBoxY) * info.scale;
                    }
            continue;
        }
        if (std::find(IMAGE_FORMATS.begin(), IMAGE_FORMATS.end(), std::filesystem::path(file).extension().string()) != IMAGE_FORMATS.end()) {
            // Load image into VRAM
            SDL_Surface* surface = IMG_Load(file.c_str());
            if (!surface) continue;
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_FreeSurface(surface);
            if (!texture) continue;
            // Store it by filename
            std::string name = std::filesystem::path(file).stem().string(); // "cat" from ./assets/cat.png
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
        if (std::find(SOUND_FORMATS.begin(), SOUND_FORMATS.end(), std::filesystem::path(file).extension().string()) != SOUND_FORMATS.end()) {
            Mix_Chunk* chunk = Mix_LoadWAV(file.c_str());
            if (!chunk) continue;
            // Store it by filename
            std::string name = std::filesystem::path(file).stem().string(); // "meow" from ./assets/meow.mp3
            sounds[name] = chunk;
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

// TEMPORARY: Super simple sound player that is probably not how Scratch actually does it, but it's a start
void SDLPlatform::platformPlaySound(const std::string& assetId) {
    auto it = sounds.find(assetId);
    if (it == sounds.end()) {
        std::cout << "Sound not loaded: " << assetId << "\n";
        return;
    }
    if (Mix_PlayChannel(-1, it->second, 0) < 0)
        std::cout << "Mix_PlayChannel failed: " << Mix_GetError() << "\n";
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
            if (costume.width == 0 || costume.height == 0) continue;  // Asset never loaded

            // Stage pixels per costume pixel. This depends on the sprite's size and the bitmap resolution
            const double scale = clone.size / 100.0 / costume.bitmapResolution;

            // Find the texture for this costume
            SDL_Texture* texture = nullptr;
            if (costume.dataFormat == "svg") {
                texture = getSvgTexture(costume, scale);  // Rasterized at the displayed size, cached
                SDL_SetTextureScaleMode(texture, SDL_ScaleModeLinear);  // Smooth pixels
            } else {
                auto it = textures.find(costume.assetId);
                if (it != textures.end()) texture = it->second;
                SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);  // Sharp pixels
            }
            if (!texture) continue;  // Texture not found

            // Rotation center, in stage pixels
            const double cx = costume.rotationCenterX * scale;
            const double cy = costume.rotationCenterY * scale;

            // Check if the sprite should be flipped
            bool flip = clone.rotationStyle == RotationStyle::LEFT_RIGHT && clone.direction < 0.0;
            double angle = clone.rotationStyle == RotationStyle::ALL_AROUND ? clone.direction - 90.0 : 0.0;

            // The destination size comes from the costume's size, not the texture's
            SDL_FRect dst;
            dst.w = static_cast<float>(costume.width * scale);
            dst.h = static_cast<float>(costume.height * scale);
            double pivotX = flip ? dst.w - cx : cx;   // Mirrored sprite -> mirrored pivot
            dst.x = static_cast<float>(240.0 + clone.x - pivotX);
            dst.y = static_cast<float>(180.0 - clone.y - cy);
            SDL_FPoint pivot = { static_cast<float>(pivotX), static_cast<float>(cy) };

            // Effects
            SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
            const double ghost = std::clamp(static_cast<double>(clone.effects.ghost), 0.0, 100.0);
            SDL_SetTextureAlphaMod(texture, static_cast<Uint8>(std::round((1.0 - ghost / 100.0) * 255.0)));

            // Render the sprite
            SDL_RenderCopyExF(renderer, texture, nullptr, &dst, angle, &pivot,
                            flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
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