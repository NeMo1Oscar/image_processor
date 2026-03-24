#pragma once

#include <cstddef>
#include <vector>

#include "color.h"
class Image {
public:
    Image();

    Image(size_t width, size_t height);

    size_t GetWidth() const;

    size_t GetHeight() const;

    Color& GetPixel(size_t row, size_t col);

    const Color& GetPixel(size_t row, size_t col) const;

    void SetPixel(size_t row, size_t col, const Color& color);

    void Resize(size_t new_width, size_t new_height);

private:
    size_t width_;
    size_t height_;
    std::vector<std::vector<Color>> pixels_;
};
