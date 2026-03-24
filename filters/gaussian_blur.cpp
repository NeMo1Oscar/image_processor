#include "gaussian_blur.h"

#include <algorithm>
#include <cmath>
#include <vector>

static const float SIGMA_MULTIPLIER = 3.0f;
static const float GAUSSIAN_DENOMINATOR = 2.0f;
GaussianBlurFilter::GaussianBlurFilter(float sigma) : sigma_(sigma) {
}

void GaussianBlurFilter::Apply(Image& image) {
    int radius = static_cast<int>(std::ceil(sigma_ * SIGMA_MULTIPLIER));
    if (radius < 1) {
        radius = 1;
    }

    std::vector<float> kernel(static_cast<size_t>(2 * radius + 1));
    float kernel_sum = 0.0f;

    for (int i = -radius; i <= radius; ++i) {
        float value = std::exp(-static_cast<float>(i * i) / (GAUSSIAN_DENOMINATOR * sigma_ * sigma_));
        kernel[static_cast<size_t>(i + radius)] = value;
        kernel_sum += value;
    }

    for (size_t i = 0; i < kernel.size(); ++i) {
        kernel[i] /= kernel_sum;
    }

    const size_t height = image.GetHeight();
    const size_t width = image.GetWidth();

    Image temp(width, height);

    for (size_t row = 0; row < height; ++row) {
        for (size_t col = 0; col < width; ++col) {
            float sum_r = 0.0f;
            float sum_g = 0.0f;
            float sum_b = 0.0f;

            for (int k = -radius; k <= radius; ++k) {
                int src_col = static_cast<int>(col) + k;
                src_col = std::max(0, std::min(src_col, static_cast<int>(width) - 1));

                const Color& pixel = image.GetPixel(row, static_cast<size_t>(src_col));
                float weight = kernel[static_cast<size_t>(k + radius)];

                sum_r += pixel.GetRed() * weight;
                sum_g += pixel.GetGreen() * weight;
                sum_b += pixel.GetBlue() * weight;
            }

            temp.SetPixel(row, col, Color(sum_r, sum_g, sum_b));
        }
    }

    for (size_t row = 0; row < height; ++row) {
        for (size_t col = 0; col < width; ++col) {
            float sum_r = 0.0f;
            float sum_g = 0.0f;
            float sum_b = 0.0f;

            for (int k = -radius; k <= radius; ++k) {
                int src_row = static_cast<int>(row) + k;
                src_row = std::max(0, std::min(src_row, static_cast<int>(height) - 1));

                const Color& pixel = temp.GetPixel(static_cast<size_t>(src_row), col);
                float weight = kernel[static_cast<size_t>(k + radius)];

                sum_r += pixel.GetRed() * weight;
                sum_g += pixel.GetGreen() * weight;
                sum_b += pixel.GetBlue() * weight;
            }

            Color result(sum_r, sum_g, sum_b);
            result.Clamp();
            image.SetPixel(row, col, result);
        }
    }
}
