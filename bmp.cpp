#include "bmp.h"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <vector>

static const int32_t BMP_FILE_HEADER_SIZE = 14;
static const int32_t BMP_INFO_HEADER_SIZE = 40;
static const int16_t BITS_PER_PIXEL = 24;
static const int16_t BMP_SIGNATURE = 0x4D42;
static const float MAX_COLOR_VALUE = 255.0f;
static const float ROUNDING_OFFSET = 0.5f;

#pragma pack(push, 1)
struct BmpFileHeader {
    uint16_t signature;
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t data_offset;
};

struct BmpInfoHeader {
    uint32_t header_size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bits_per_pixel;
    uint32_t compression;
    uint32_t image_size;
    int32_t x_pixels_per_m;
    int32_t y_pixels_per_m;
    uint32_t colors_used;
    uint32_t colors_important;
};
#pragma pack(pop)

Image ReadBmp(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + file_path);
    }

    BmpFileHeader file_header;
    file.read(reinterpret_cast<char*>(&file_header), sizeof(file_header));

    if (file_header.signature != BMP_SIGNATURE) {
        throw std::runtime_error("Not a BMP file: " + file_path);
    }

    BmpInfoHeader info_header;
    file.read(reinterpret_cast<char*>(&info_header), sizeof(info_header));

    if (info_header.bits_per_pixel != BITS_PER_PIXEL) {
        throw std::runtime_error("Only 24-bit BMP is supported");
    }

    if (info_header.compression != 0) {
        throw std::runtime_error("Compressed BMP is not supported");
    }

    const int32_t width = info_header.width;
    const int32_t height = std::abs(info_header.height);
    const bool top_down = (info_header.height < 0);

    Image image(static_cast<size_t>(width), static_cast<size_t>(height));

    const int32_t padding = (4 - (width * 3) % 4) % 4;

    file.seekg(file_header.data_offset, std::ios::beg);

    for (int32_t y = 0; y < height; ++y) {
        const size_t row = top_down ? static_cast<size_t>(y) : static_cast<size_t>(height - 1 - y);

        for (int32_t x = 0; x < width; ++x) {
            uint8_t bgr[3];
            file.read(reinterpret_cast<char*>(bgr), 3);

            float blue = static_cast<float>(bgr[0]) / MAX_COLOR_VALUE;
            float green = static_cast<float>(bgr[1]) / MAX_COLOR_VALUE;
            float red = static_cast<float>(bgr[2]) / MAX_COLOR_VALUE;

            image.SetPixel(row, static_cast<size_t>(x), Color(red, green, blue));
        }

        file.seekg(padding, std::ios::cur);
    }

    return image;
}

void WriteBmp(const std::string& file_path, const Image& image) {
    std::ofstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create file: " + file_path);
    }

    const int32_t width = static_cast<int32_t>(image.GetWidth());
    const int32_t height = static_cast<int32_t>(image.GetHeight());
    const int32_t padding = (4 - (width * 3) % 4) % 4;
    const uint32_t data_size = static_cast<uint32_t>((width * 3 + padding) * height);

    BmpFileHeader file_header;
    file_header.signature = BMP_SIGNATURE;
    file_header.file_size = BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + data_size;
    file_header.reserved1 = 0;
    file_header.reserved2 = 0;
    file_header.data_offset = BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE;

    BmpInfoHeader info_header;
    info_header.header_size = BMP_INFO_HEADER_SIZE;
    info_header.width = width;
    info_header.height = height;
    info_header.planes = 1;
    info_header.bits_per_pixel = BITS_PER_PIXEL;
    info_header.compression = 0;
    info_header.image_size = data_size;
    info_header.x_pixels_per_m = 0;
    info_header.y_pixels_per_m = 0;
    info_header.colors_used = 0;
    info_header.colors_important = 0;

    file.write(reinterpret_cast<const char*>(&file_header), sizeof(file_header));
    file.write(reinterpret_cast<const char*>(&info_header), sizeof(info_header));

    const std::vector<uint8_t> padding_bytes(padding, 0);

    for (int32_t y = height - 1; y >= 0; --y) {
        for (int32_t x = 0; x < width; ++x) {
            const Color& pixel = image.GetPixel(static_cast<size_t>(y), static_cast<size_t>(x));

            uint8_t bgr[3];
            bgr[0] = static_cast<uint8_t>(std::min(1.0f, std::max(0.0f, pixel.GetBlue())) * MAX_COLOR_VALUE +
                                          ROUNDING_OFFSET);
            bgr[1] = static_cast<uint8_t>(std::min(1.0f, std::max(0.0f, pixel.GetGreen())) * MAX_COLOR_VALUE +
                                          ROUNDING_OFFSET);
            bgr[2] = static_cast<uint8_t>(std::min(1.0f, std::max(0.0f, pixel.GetRed())) * MAX_COLOR_VALUE +
                                          ROUNDING_OFFSET);

            file.write(reinterpret_cast<const char*>(bgr), 3);
        }

        if (padding > 0) {
            file.write(reinterpret_cast<const char*>(padding_bytes.data()), padding);
        }
    }
}
