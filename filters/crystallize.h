#pragma once

#include <cstddef>

#include "../filter.h"
class CrystallizeFilter : public Filter {
public:
    explicit CrystallizeFilter(size_t block_size);

    void Apply(Image& image) override;

private:
    size_t block_size_;
};
