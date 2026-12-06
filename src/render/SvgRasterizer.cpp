#include "SvgRasterizer.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
#include "novasvg.h"

namespace {
    using DocPtr = decltype(nova::svg::Document::loadFromFile(std::string{}));
    std::unordered_map<std::string, DocPtr> docs;

    bool store(const std::string& id, DocPtr doc, int& w, int& h) {
        if (!doc) return false;
        w = static_cast<int>(std::lround(doc->width()));
        h = static_cast<int>(std::lround(doc->height()));
        docs[id] = std::move(doc);
        return true;
    }

    // Reads the root <svg>'s viewBox origin, and how much the image is scaled relative to the viewBox
    template <class Doc>
    void readViewBox(const Doc& doc, SvgRasterizer::SvgInfo& info) {
        info.viewBoxX = 0;  // These defaults mean "no adjustment"
        info.viewBoxY = 0;
        info.scale = 1.0;

        const auto root = doc.documentElement();
        std::string vb = root.getAttribute("viewBox");  // Copied, to be safe about lifetimes
        const std::string widthAttr = root.getAttribute("width");

        std::replace(vb.begin(), vb.end(), ',', ' ');
        double x, y, w, h;
        if (std::sscanf(vb.c_str(), "%lf %lf %lf %lf", &x, &y, &w, &h) != 4 || w <= 0) return;

        info.viewBoxX = x;
        info.viewBoxY = y;
        const double wpx = std::atof(widthAttr.c_str());  // Plain numbers only; "10cm" would parse as 10
        if (wpx > 0) info.scale = wpx / w;
    }
}

namespace SvgRasterizer {

bool loadFile(const std::string& id, const std::string& path, SvgInfo& info) {
    auto doc = nova::svg::Document::loadFromFile(path);
    if (!doc) return false;
    readViewBox(*doc, info);                    // Before store() moves the document away
    return store(id, std::move(doc), info.width, info.height);
}

bool loadMemory(const std::string& id, const char* data, size_t len, SvgInfo& info) {
    auto doc = nova::svg::Document::loadFromData(std::string(data, len));
    if (!doc) return false;
    readViewBox(*doc, info);
    return store(id, std::move(doc), info.width, info.height);
}

bool rasterize(const std::string& id, int width, int height, RasterImage& out) {
    auto it = docs.find(id);
    if (it == docs.end()) return false;
    width  = std::clamp(width, 1, 2048);
    height = std::clamp(height, 1, 2048);

    auto bitmap = it->second->renderToBitmap(width, height);
    if (bitmap.width() <= 0) return false;
    bitmap.convertToRGBA();  // Premultiplied ARGB -> straight RGBA

    out.width  = bitmap.width();
    out.height = bitmap.height();
    out.rgba.resize(static_cast<size_t>(out.width) * out.height * 4);
    const uint8_t* src = bitmap.data();
    for (int y = 0; y < out.height; y++)  // Row by row, because stride can be wider than width*4
        std::copy_n(src + static_cast<size_t>(y) * bitmap.stride(), out.width * 4,
                    out.rgba.data() + static_cast<size_t>(y) * out.width * 4);
    return true;
}

void unload(const std::string& id) { docs.erase(id); }
void clear() { docs.clear(); }

double quantizeScale(double s) {
    if (s <= 0.0) return 1.0;
    const double step = 1.05;
    return std::pow(step, std::ceil(std::log(s) / std::log(step)));
}

}