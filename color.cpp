#include "color.h"

#include <algorithm>

Color::Color() : red_(0.0f), green_(0.0f), blue_(0.0f) {
}

Color::Color(float r, float g, float b) : red_(r), green_(g), blue_(b) {
}

float Color::GetRed() const {
    return red_;
}

float Color::GetGreen() const {
    return green_;
}

float Color::GetBlue() const {
    return blue_;
}

void Color::SetRed(float value) {
    red_ = value;
}

void Color::SetGreen(float value) {
    green_ = value;
}

void Color::SetBlue(float value) {
    blue_ = value;
}

void Color::Clamp() {
    red_ = std::min(1.0f, std::max(0.0f, red_));
    green_ = std::min(1.0f, std::max(0.0f, green_));
    blue_ = std::min(1.0f, std::max(0.0f, blue_));
}
