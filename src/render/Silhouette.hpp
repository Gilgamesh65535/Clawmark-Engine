#pragma once

#include <cstdint>

class Silhouette {
public:
    double width;
    double height;
    uint8_t* colorData = nullptr;

    void update(const uint8_t* bitmapData, const bool isPremultiplied = false) {
        // Stub
    }
};