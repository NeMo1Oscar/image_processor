#pragma once

#include <cstddef>

#include "../filter.h"
class CropFilter : public Filter {
public:
    explicit CropFilter(size_t width, size_t height);
    void Apply(Image& image) override;

private:
    size_t target_width_;
    size_t target_height_;
};
