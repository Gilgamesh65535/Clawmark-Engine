#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct RasterImage {
    int width = 0, height = 0;
    std::vector<uint8_t> rgba;  // Straight alpha, width*height*4 bytes, row-major
};

namespace SvgRasterizer {
    struct SvgInfo {
        int width = 0, height = 0;  // Intrinsic size in pixels
        double viewBoxX = 0, viewBoxY = 0;  // Origin of the viewBox, in SVG units
        double scale = 1.0;  // Rendered pixels per viewBox unit
    };

    // Parse an SVG once
    bool loadFile(const std::string& assetId, const std::string& path, SvgInfo& info);
    bool loadMemory(const std::string& assetId, const char* data, size_t length, SvgInfo& info);  // For pack files on consoles

    bool rasterize(const std::string& assetId, int width, int height, RasterImage& out);

    void unload(const std::string& assetId);
    void clear();

    // Snap a size scale to coarse steps so a grow/shrink animation doesn't re-rasterize every frame
    double quantizeScale(double scale);
}