#pragma once

#include "core/SceneObject.h"
#include "core/Vector.h"
#include "core/Ray.h"

class Triangle3 : public SceneObject
{

public:

    // Vertexes
    Vector3 v0, v1, v2;

    //Normal vector
    Vector3 n;

    // Declaration of the constructor
    Triangle3(Vector3 v0_, Vector3 v1_, Vector3 v2_);

    bool Intersect(const Ray3& ray, Ray3& reflection) const override;


};