#pragma once
#include "HitRecord.h"
#include "core/Ray.h"
#include "geometry/Sphere.h"
#include "geometry/Triangle.h"

bool intersect(const Ray3&, const Triangle3&, const HitRecord&);

bool intersect(const Ray3&, const Sphere&, const HitRecord&);
