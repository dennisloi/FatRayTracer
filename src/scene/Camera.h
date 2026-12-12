#pragma once

#include <memory>
#include "../geometry/Sphere.h"
#include "core/Vector.h"
#include "rendering/common/PixelBuffer.h"

enum class ProjectionType {
    Prospective,
    Orthographic
};

class Camera3
{
public:
    // Origin and direction
    Vector3 origin, direction;

    // Focal length
    float focalLength;

    // Canvas size
    float width, height;

    // Type of projection
    ProjectionType projection = ProjectionType::Prospective;

    // Constructor
    Camera3(Vector3 origin_, Vector3 direction_, float focalLength_, float width_, float height_);

    void render(PixelBuffer& pixelBuffer,
    std::vector<std::shared_ptr<SceneObject>>& objects,
    int startX, int endX, int startY, int endY);
};