#pragma once

#include <memory>
#include <string>
#include <vector>

#include "filter.h"

struct FilterDescriptor {
    std::string name;
    std::vector<std::string> params;
};

struct PipelineConfig {
    std::string input_path;
    std::string output_path;
    std::vector<FilterDescriptor> filter_descriptors;
};

PipelineConfig ParseArgs(int argc, const char* argv[]);

std::vector<std::unique_ptr<Filter>> CreateFilters(const std::vector<FilterDescriptor>& descriptors);

void PrintHelp();
