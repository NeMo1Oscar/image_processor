#pragma once

#include <vector>

#include "../filter.h"
class MatrixFilter : public Filter {
public:
    void Apply(Image& image) override;

protected:
    virtual std::vector<std::vector<float>> GetMatrix() const = 0;
};
