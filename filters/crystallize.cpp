#include "crystallize.h"

#include <algorithm>

CrystallizeFilter::CrystallizeFilter(size_t block_size) : block_size_(block_size) {
}

void CrystallizeFilter::Apply(Image& image) {
    const size_t height = image.GetHeight();
    const size_t width = image.GetWidth();

    for (size_t block_row = 0; block_row < height; block_row += block_size_) {
        for (size_t block_col = 0; block_col < width; block_col += block_size_) {
            size_t row_end = std::min(block_row + block_size_, height);
            size_t col_end = std::min(block_col + block_size_, width);

            float sum_r = 0.0f;
            float sum_g = 0.0f;
            float sum_b = 0.0f;
            size_t pixel_count = 0;

            for (size_t row = block_row; row < row_end; ++row) {
                for (size_t col = block_col; col < col_end; ++col) {
                    const Color& pixel = image.GetPixel(row, col);
                    sum_r += pixel.GetRed();
                    sum_g += pixel.GetGreen();
                    sum_b += pixel.GetBlue();
                    ++pixel_count;
                }
            }

            Color avg_color(sum_r / static_cast<float>(pixel_count), sum_g / static_cast<float>(pixel_count),
                            sum_b / static_cast<float>(pixel_count));

            for (size_t row = block_row; row < row_end; ++row) {
                for (size_t col = block_col; col < col_end; ++col) {
                    image.SetPixel(row, col, avg_color);
                }
            }
        }
    }
}
