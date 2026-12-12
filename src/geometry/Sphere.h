#pragma once

#include "../core/Vector.h"

class Sphere
{

public:

    [[nodiscard]] const Vector3& getO() const {return Origin;}
    [[nodiscard]] const float& getR() const {return radius;}

    // Declaration of the constructor
    Sphere(Vector3 Origin_, float radius_);

    //bool Intersect(const Ray3& ray, Ray3& reflection) const;

private:

    Vector3 Origin;
    float radius;

};