#pragma once

class Color {
public:
    float r, g, b, a{};

    // Parametric constructor
    Color(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 255.0f);

    Color operator+(const Color &other) const;
    Color operator*(const Color &other) const;
    Color operator*(const float &val) const;
    Color operator/(const float &val) const;
};

Color averageColors(const Color &color0, const Color &color1);

// Color randomColor(); TODO
