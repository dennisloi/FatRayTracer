#pragma once

#include <limits>

#include "geometry/Triangle.h"

struct HitRecord
{
    float t = std::numeric_limits<float>::infinity();
    Vector3 position{};
    Vector3 normal{};;
};