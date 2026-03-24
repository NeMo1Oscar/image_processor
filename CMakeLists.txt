cmake_minimum_required(VERSION 3.10)
project(image_processor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(image_processor
    main.cpp
    color.cpp
    image.cpp
    bmp.cpp
    controller.cpp
    filters/matrix_filter.cpp
    filters/crop.cpp
    filters/grayscale.cpp
    filters/negative.cpp
    filters/sharpening.cpp
    filters/edge_detection.cpp
    filters/gaussian_blur.cpp
    filters/crystallize.cpp
)
