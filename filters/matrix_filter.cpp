#include "matrix_filter.h"

#include <algorithm>
#include <cstddef>

void MatrixFilter::Apply(Image& image) {
    const std::vector<std::vector<float>> matrix = GetMatrix();
    const int matrix_size = static_cast<int>(matrix.size());
    const int half = matrix_size / 2;

    const size_t height = image.GetHeight();
    const size_t width = image.GetWidth();

    Image result(width, height);

    for (size_t row = 0; row < height; ++row) {
        for (size_t col = 0; col < width; ++col) {
            float sum_r = 0.0f;
            float sum_g = 0.0f;
            float sum_b = 0.0f;

            for (int dy = -half; dy <= half; ++dy) {
                for (int dx = -half; dx <= half; ++dx) {
                    int src_row = static_cast<int>(row) + dy;
                    int src_col = static_cast<int>(col) + dx;

                    src_row = std::max(0, std::min(src_row, static_cast<int>(height) - 1));
                    src_col = std::max(0, std::min(src_col, static_cast<int>(width) - 1));

                    const Color& pixel = image.GetPixel(static_cast<size_t>(src_row), static_cast<size_t>(src_col));

                    float weight = matrix[static_cast<size_t>(dy + half)][static_cast<size_t>(dx + half)];

                    sum_r += pixel.GetRed() * weight;
                    sum_g += pixel.GetGreen() * weight;
                    sum_b += pixel.GetBlue() * weight;
                }
            }

            Color new_pixel(sum_r, sum_g, sum_b);
            new_pixel.Clamp();
            result.SetPixel(row, col, new_pixel);
        }
    }

    image = result;
}
