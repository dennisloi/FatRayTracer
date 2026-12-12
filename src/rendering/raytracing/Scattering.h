#pragma once
#include "HitRecord.h"
#include "core/Ray.h"

Ray3 reflect(const Ray3& ray, const HitRecord& hit);
