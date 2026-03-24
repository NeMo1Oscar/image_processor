#pragma once

#include "matrix_filter.h"
class SharpeningFilter : public MatrixFilter {
protected:
    std::vector<std::vector<float>> GetMatrix() const override;
};
