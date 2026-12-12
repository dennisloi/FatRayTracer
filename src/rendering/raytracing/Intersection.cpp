//
// Created by p4nzer96 on 02/12/26.
//

#include "Intersection.h"

#include <cmath>

#include "SFML/Graphics/Shader.hpp"

bool intersect(const Ray3& ray, const Triangle3& triangle, HitRecord& hit) {

    const Vector3& n {triangle.getN()};
    const Vector3& v0 {triangle.getV0()};
    const Vector3& v1 {triangle.getV1()};
    const Vector3& v2 {triangle.getV2()};

    //bool intersected = false;

    const float normal_dot_dir {dot(n, ray.direction)};

    // Check if the line is parallel to the plane
    if (normal_dot_dir < MIN_LENGTH) {
        return false;
    }

    const float d {-dot(n, triangle.getV0())};  // TODO: private member attribute?

    const float t {-(dot(n, ray.origin) + d)/ normal_dot_dir};

    // Compute the independent value (t) of the line's formula at the intersection
    // with the plane
    // float t = dot(n, v0 - ray.origin) / normal_dot_dir;

    // If t is negative, the intersection point is behind the origin
    if (t < 0) {
        return false;
    }

    // Calculate the intersection point
    const Vector3 intersection {ray.origin + ray.direction * t};

    //Edges tests to check if the intersection point is inside the triangle
    const Vector3 edge0 = v1 - v0;
    Vector3 c0 = intersection - v0;
    if (dot(n, cross(edge0, c0)) < 0) return false;

    const Vector3 edge1 = v2 - v1;
    Vector3 c1 = intersection - v1;
    if (dot(n, cross(edge1, c1)) < 0) return false;

    const Vector3 edge2 = v0 - v2;
    Vector3 c2 = intersection - v2;
    if (dot(n, cross(edge2, c2)) < 0) return false;

    // If all the checks fails, the ray intersects the triangle

    // Updating the HitRecord
    hit.t = t;
    hit.normal = n;
    hit.position = intersection;

    return true;

}

// TODO: To Check
bool intersect(const Ray3& ray, const Sphere& sphere, HitRecord& hit) {
    // Calculate the vector from the ray origin to the sphere center

    const Vector3& sphereOrigin {sphere.getO()};
    const float& radius {sphere.getR()};
    const Vector3 L {sphereOrigin - ray.origin}; // Sphere's center - Ray's origin

    // Calculate the projection of L onto the ray direction
    const float tc = dot(L, ray.direction);

    // Calculate the squared distance from the sphere center to the projection point
    const float d2 = dot(L, L) - tc * tc;

    // Check if the distance squared is greater than the radius squared
    const float radius2 = radius * radius;

    if (d2 > radius2)
        return false; // No intersection

    // Calculate the distance from the projection point to the intersection points
    const float t1c = std::sqrt(radius2 - d2); // Distance from the projection to the intersection points

    // Choose the closest positive intersection point

    float t = tc - t1c; // First intersection point (case: intersection from outside the sphere)

    if (t <= 0.0f)  // The intersection is not outside the sphere
    {
        t = tc + t1c;  // Second intersection point (case: intersection from inside the sphere)

        if (t <= 0.0f) // No intersection
            return false;
    }

    // Case intersection (either from the outside or inside the sphere)

    hit.t = t;
    hit.position = ray.origin + ray.direction * t;
    hit.normal = (hit.position - sphereOrigin) / radius;

    return true;
}
