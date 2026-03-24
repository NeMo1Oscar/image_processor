#include "controller.h"

#include <iostream>
#include <stdexcept>

#include "filters/crop.h"
#include "filters/crystallize.h"
#include "filters/edge_detection.h"
#include "filters/gaussian_blur.h"
#include "filters/grayscale.h"
#include "filters/negative.h"
#include "filters/sharpening.h"

void PrintHelp() {
    std::cout << "Usage: image_processor input.bmp output.bmp " << "[-filter1 param1 ...] [-filter2 ...]" << std::endl;
    std::cout << std::endl;
    std::cout << "Available filters:" << std::endl;
    std::cout << "  -crop width height    Crop to given size (top-left corner)" << std::endl;
    std::cout << "  -gs                   Convert to grayscale" << std::endl;
    std::cout << "  -neg                  Invert colors (negative)" << std::endl;
    std::cout << "  -sharp                Sharpen image" << std::endl;
    std::cout << "  -edge threshold       Edge detection (0.0 to 1.0)" << std::endl;
    std::cout << "  -blur sigma           Gaussian blur" << std::endl;
    std::cout << "  -crystallize size     Crystallize effect (block size in pixels)" << std::endl;
}

PipelineConfig ParseArgs(int argc, const char* argv[]) {
    if (argc < 3) {
        throw std::runtime_error("Not enough arguments. Use without arguments for help.");
    }

    PipelineConfig config;
    config.input_path = argv[1];
    config.output_path = argv[2];

    int i = 3;
    while (i < argc) {
        std::string arg = argv[i];

        if (arg.empty() || arg[0] != '-') {
            throw std::runtime_error("Expected filter name starting with '-', got: " + arg);
        }

        FilterDescriptor descriptor;
        descriptor.name = arg;
        ++i;

        while (i < argc) {
            std::string next_arg = argv[i];
            if (!next_arg.empty() && next_arg[0] == '-') {
                bool is_number = false;
                if (next_arg.size() > 1) {
                    char second_char = next_arg[1];
                    if (second_char >= '0' && second_char <= '9') {
                        is_number = true;
                    }
                }
                if (!is_number) {
                    break;
                }
            }
            descriptor.params.push_back(next_arg);
            ++i;
        }

        config.filter_descriptors.push_back(descriptor);
    }

    return config;
}

std::vector<std::unique_ptr<Filter>> CreateFilters(const std::vector<FilterDescriptor>& descriptors) {
    std::vector<std::unique_ptr<Filter>> filters;

    for (const auto& desc : descriptors) {
        if (desc.name == "-crop") {
            if (desc.params.size() != 2) {
                throw std::runtime_error("-crop requires 2 parameters: width height");
            }
            size_t width = std::stoul(desc.params[0]);
            size_t height = std::stoul(desc.params[1]);
            filters.push_back(std::make_unique<CropFilter>(width, height));

        } else if (desc.name == "-gs") {
            if (!desc.params.empty()) {
                throw std::runtime_error("-gs takes no parameters");
            }
            filters.push_back(std::make_unique<GrayscaleFilter>());

        } else if (desc.name == "-neg") {
            if (!desc.params.empty()) {
                throw std::runtime_error("-neg takes no parameters");
            }
            filters.push_back(std::make_unique<NegativeFilter>());

        } else if (desc.name == "-sharp") {
            if (!desc.params.empty()) {
                throw std::runtime_error("-sharp takes no parameters");
            }
            filters.push_back(std::make_unique<SharpeningFilter>());

        } else if (desc.name == "-edge") {
            if (desc.params.size() != 1) {
                throw std::runtime_error("-edge requires 1 parameter: threshold");
            }
            float threshold = std::stof(desc.params[0]);
            filters.push_back(std::make_unique<EdgeDetectionFilter>(threshold));

        } else if (desc.name == "-blur") {
            if (desc.params.size() != 1) {
                throw std::runtime_error("-blur requires 1 parameter: sigma");
            }
            float sigma = std::stof(desc.params[0]);
            filters.push_back(std::make_unique<GaussianBlurFilter>(sigma));

        } else if (desc.name == "-crystallize") {
            if (desc.params.size() != 1) {
                throw std::runtime_error("-crystallize requires 1 parameter: block_size");
            }
            size_t block_size = std::stoul(desc.params[0]);
            if (block_size == 0) {
                throw std::runtime_error("-crystallize block_size must be > 0");
            }
            filters.push_back(std::make_unique<CrystallizeFilter>(block_size));

        } else {
            throw std::runtime_error("Unknown filter: " + desc.name);
        }
    }

    return filters;
}
