#include "grayscale.h"

static const float RED_COEFF = 0.299f;
static const float GREEN_COEFF = 0.587f;
static const float BLUE_COEFF = 0.114f;

void GrayscaleFilter::Apply(Image& image) {
    for (size_t row = 0; row < image.GetHeight(); ++row) {
        for (size_t col = 0; col < image.GetWidth(); ++col) {
            Color& pixel = image.GetPixel(row, col);
            float gray = RED_COEFF * pixel.GetRed() + GREEN_COEFF * pixel.GetGreen() + BLUE_COEFF * pixel.GetBlue();
            pixel.SetRed(gray);
            pixel.SetGreen(gray);
            pixel.SetBlue(gray);
        }
    }
}
