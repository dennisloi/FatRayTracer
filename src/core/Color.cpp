
#include "core/Color.h"

// Parametric constructor
Color::Color(const float red, const float green, const float blue, const float alpha)
    : r(red), g(green), b(blue), a(alpha) {}

Color Color::operator+(const Color &other) const {
    const float red {r + other.r > 255 ? 255 : r + other.r};
    const float green {g + other.g > 255 ? 255 : g + other.g};
    const float blue {b + other.b > 255 ? 255 : b + other.b};
    const float alpha {a + other.a > 255 ? 255 : a + other.a};
    return {red, green, blue, alpha};
}

Color Color::operator*(const Color &other) const
{
    const float red {r * other.r};
    const float green {g * other.g};
    const float blue  {b * other.b};

    return {red, green, blue};
}

Color Color::operator*(const float& val) const
{
    const float red {r * val};
    const float green {g * val};
    const float blue {b * val};
    const float alpha {a * val};

    return {red, green, blue, alpha};
}

Color Color::operator/(const float& val) const
{
    const float red {r / val};
    const float green {g / val};
    const float blue  {b / val};
    const float alpha {a / val};

    return {red, green, blue, alpha};
}


Color averageColors(const Color& color0, const Color& color1){
    const float red {color0.r + color1.r};
    const float green {color0.g + color1.g};
    const float blue {color0.b + color1.b};

    return {red / 2, green / 2, blue / 2};
}

