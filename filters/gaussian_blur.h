#pragma once

#include "../filter.h"
class GaussianBlurFilter : public Filter {
public:
    explicit GaussianBlurFilter(float sigma);

    void Apply(Image& image) override;

private:
    float sigma_;
};
