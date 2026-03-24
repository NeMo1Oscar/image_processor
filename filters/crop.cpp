#include "crop.h"

#include <algorithm>

CropFilter::CropFilter(size_t width, size_t height) : target_width_(width), target_height_(height) {
}

void CropFilter::Apply(Image& image) {
    size_t new_width = std::min(target_width_, image.GetWidth());
    size_t new_height = std::min(target_height_, image.GetHeight());

    Image result(new_width, new_height);

    for (size_t row = 0; row < new_height; ++row) {
        for (size_t col = 0; col < new_width; ++col) {
            result.SetPixel(row, col, image.GetPixel(row, col));
        }
    }

    image = result;
}
