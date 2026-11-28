#pragma once
#include "core/SceneObject.h"
#include <memory>
#include <vector>


std::vector<std::shared_ptr<SceneObject>> loadSTL(
    const std::string &fileName,
    float roughness = 0.0f,
    float emissivity = 0.0f,
    float transparency = 0.0f,
    Color color = Color());