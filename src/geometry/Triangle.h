#pragma once

#include "core/Vector.h"

class Triangle3
{

public:

    // Declaration of the constructor
    Triangle3(Vector3 v0_, Vector3 v1_, Vector3 v2_);

    [[nodiscard]] const Vector3& getV0() const {return v0;}
    [[nodiscard]] const Vector3& getV1() const {return v1;}
    [[nodiscard]] const Vector3& getV2() const {return v2;}
    [[nodiscard]] const Vector3& getN() const {return n;}

    void updateNormal();

    //bool Intersect(const Ray3& ray, Ray3& reflection) const;

private:

    // Vertexes
    Vector3 v0, v1, v2;

    //Normal vector
    Vector3 n;

};