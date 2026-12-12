#include "Triangle.h"

#include <random>

#include "rendering/raytracing/Intersection.h"


// Constructor
Triangle3::Triangle3(Vector3 v0_, Vector3 v1_, Vector3 v2_)
    : v0(v0_), v1(v1_), v2(v2_) {

    // The normal follows the right-hand rule, where the normal points on the side in which the vertex are declared counter-clockwise
    updateNormal();

}

void Triangle3::updateNormal() {
    n = normalize(cross(v1 - v0, v2 - v0));
}

// Check intersection

/*
bool Triangle3::Intersect(const Ray3& ray, Ray3& reflection) const
{
    intersection = intersect(ray, )
    // Check for transparency
    thread_local std::mt19937 gen(std::random_device{}());
    thread_local std::uniform_real_distribution dist(0.0f, 1.0f);

    if (dist(gen) < transparency)
        {
            reflection.origin = intersection + ray.direction * 10e-6; //TODO: I had to increase this from 1e-6, why?
            reflection.direction = ray.direction;
            reflection.color = ray.color * color * (transparency + 1.0f);
            return true;
        }

    // Specular reflection ray (shiny object)
    Vector3 direction = ray.direction - n * (2 * dot(ray.direction, n));

    // Add roughness

    // Sample a random direction in the hemisphere
    Vector3 randomSample = getRandomDirectionInHemisphere(n*-1);

    // Bias the random ray to the normal
    // randomSample = normalize(randomSample + n*0.5f); //Removed because I get darker and noisier results  

    // Blend the perfect reflection direction with the random sample
    float roughnessFactor = roughness * roughness;  // Square to make it sharper
    direction = normalize(lerp(direction, randomSample, roughnessFactor));

    direction = normalize(direction);

    reflection.origin = intersection + direction * 1e-6;
    reflection.direction = direction;

    reflection.color = ray.color * color;

    return true;
}*/