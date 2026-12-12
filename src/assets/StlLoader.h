#pragma once
#include <memory>
#include <vector>
#include "../scene/SceneObject.h"


std::vector<std::shared_ptr<SceneObject>> loadSTL(
    const std::string &fileName,
    float roughness = 0.0f,
    float emissivity = 0.0f,
    float transparency = 0.0f,
    Color color = Color());