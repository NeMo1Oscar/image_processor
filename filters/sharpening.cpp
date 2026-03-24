#include "sharpening.h"

static const float CENTER_WEIGHT = 5.0f;

std::vector<std::vector<float>> SharpeningFilter::GetMatrix() const {
    return {{0.0f, -1.0f, 0.0f}, {-1.0f, CENTER_WEIGHT, -1.0f}, {0.0f, -1.0f, 0.0f}};
}
