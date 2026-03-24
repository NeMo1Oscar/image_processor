#pragma once
class Color {
public:
    Color();

    Color(float r, float g, float b);

    float GetRed() const;
    float GetGreen() const;
    float GetBlue() const;

    void SetRed(float value);
    void SetGreen(float value);
    void SetBlue(float value);

    void Clamp();

private:
    float red_;
    float green_;
    float blue_;
};
