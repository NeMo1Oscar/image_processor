#include "edge_detection.h"

#include "grayscale.h"

static const float CENTER_WEIGHT = 4.0f;

EdgeDetectionFilter::EdgeDetectionFilter(float threshold) : threshold_(threshold) {
}

void EdgeDetectionFilter::Apply(Image& image) {
    GrayscaleFilter gs;
    gs.Apply(image);

    MatrixFilter::Apply(image);

    for (size_t row = 0; row < image.GetHeight(); ++row) {
        for (size_t col = 0; col < image.GetWidth(); ++col) {
            Color& pixel = image.GetPixel(row, col);
            if (pixel.GetRed() > threshold_) {
                pixel.SetRed(1.0f);
                pixel.SetGreen(1.0f);
                pixel.SetBlue(1.0f);
            } else {
                pixel.SetRed(0.0f);
                pixel.SetGreen(0.0f);
                pixel.SetBlue(0.0f);
            }
        }
    }
}

std::vector<std::vector<float>> EdgeDetectionFilter::GetMatrix() const {
    return {{0.0f, -1.0f, 0.0f}, {-1.0f, CENTER_WEIGHT, -1.0f}, {0.0f, -1.0f, 0.0f}};
}
