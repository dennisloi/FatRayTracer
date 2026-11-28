#pragma once

#include "SceneObject.h"
#include "Vector.h"
#include "Ray.h"

class Sphere : public SceneObject
{

public:

    Vector3 Origin;

    float radius;

    // Declaration of the constructor
    Sphere(Vector3 Origin_, float radius_);

    bool Intersect(const Ray3& ray, Ray3& reflection) const override;

};