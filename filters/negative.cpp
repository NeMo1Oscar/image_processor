#include "negative.h"

void NegativeFilter::Apply(Image& image) {
    for (size_t row = 0; row < image.GetHeight(); ++row) {
        for (size_t col = 0; col < image.GetWidth(); ++col) {
            Color& pixel = image.GetPixel(row, col);
            pixel.SetRed(1.0f - pixel.GetRed());
            pixel.SetGreen(1.0f - pixel.GetGreen());
            pixel.SetBlue(1.0f - pixel.GetBlue());
        }
    }
}
