#include "image.h"

#include <stdexcept>

Image::Image() : width_(0), height_(0) {
}

Image::Image(size_t width, size_t height) : width_(width), height_(height), pixels_(height, std::vector<Color>(width)) {
}

size_t Image::GetWidth() const {
    return width_;
}

size_t Image::GetHeight() const {
    return height_;
}

Color& Image::GetPixel(size_t row, size_t col) {
    if (row >= height_ || col >= width_) {
        throw std::out_of_range("Pixel coordinates out of range");
    }
    return pixels_[row][col];
}

const Color& Image::GetPixel(size_t row, size_t col) const {
    if (row >= height_ || col >= width_) {
        throw std::out_of_range("Pixel coordinates out of range");
    }
    return pixels_[row][col];
}

void Image::SetPixel(size_t row, size_t col, const Color& color) {
    if (row >= height_ || col >= width_) {
        throw std::out_of_range("Pixel coordinates out of range");
    }
    pixels_[row][col] = color;
}

void Image::Resize(size_t new_width, size_t new_height) {
    width_ = new_width;
    height_ = new_height;
    pixels_.assign(new_height, std::vector<Color>(new_width));
}
