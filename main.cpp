#include <iostream>

#include "bmp.h"
#include "controller.h"

int main(int argc, const char* argv[]) {
    if (argc == 1) {
        PrintHelp();
        return 0;
    }

    try {
        PipelineConfig config = ParseArgs(argc, argv);

        Image image = ReadBmp(config.input_path);

        std::vector<std::unique_ptr<Filter>> filters = CreateFilters(config.filter_descriptors);

        for (const auto& filter : filters) {
            filter->Apply(image);
        }

        WriteBmp(config.output_path, image);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
