#pragma once
#include "core/Color.h"

// TODO: Check init values
class Material {
public:
    Color color{};
    float roughness{0.0f};
    float transparency{0.0f};
    float emissivity{0.0f};
};