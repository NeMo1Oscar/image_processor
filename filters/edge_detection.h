#pragma once

#include "matrix_filter.h"
class EdgeDetectionFilter : public MatrixFilter {
public:
    explicit EdgeDetectionFilter(float threshold);

    void Apply(Image& image) override;

protected:
    std::vector<std::vector<float>> GetMatrix() const override;

private:
    float threshold_;
};
