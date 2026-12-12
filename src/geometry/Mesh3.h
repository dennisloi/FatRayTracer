#pragma once
#include "Triangle.h"
#include "scene/SceneObject.h"

class Mesh3
{
public:
    void addTriangle(const Triangle3& triangle);

private:
    std::vector<Triangle3> triangles;
};