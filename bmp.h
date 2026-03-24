#pragma once

#include <string>

#include "image.h"

Image ReadBmp(const std::string& file_path);

void WriteBmp(const std::string& file_path, const Image& image);
