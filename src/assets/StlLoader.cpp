//
// Created by p4nzer96 on 21/11/26.
//

#include "../geometry/Triangle.h"
#include "core/Color.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <linux/input.h>
#include <memory>
#include <vector>

#include "../geometry/Mesh3.h"

constexpr std::size_t HEADER_SIZE {80};
constexpr std::size_t ABC_SIZE {2};

SceneObject loadSTL(const std::string &fileName, float roughness, float emissivity,
                                                  float transparency, Color color) {
    std::vector<std::shared_ptr<SceneObject>> objects;

    std::ifstream file(fileName, std::ios::binary);
    //if (!file.is_open()) {
    //    std::cerr << "Failed to open file!" << std::endl;
    //}

    std::uint32_t numTriangles;

    file.seekg(HEADER_SIZE);  // The header is generally ignored, so we'll read the file starting at the HEADER_SIZE position

    file.read(reinterpret_cast<char *>(&numTriangles), sizeof(unsigned int));
    std::cout << "Number of triangles: " << numTriangles << std::endl;

    Mesh3 suzanne;

    for (int i = 0; i < numTriangles; i++) {
        float normal_x, normal_y, normal_z;
        float v1_x, v1_y, v1_z;
        float v2_x, v2_y, v2_z;
        float v3_x, v3_y, v3_z;

        file.read(reinterpret_cast<char *>(&normal_x), sizeof(float));
        file.read(reinterpret_cast<char *>(&normal_y), sizeof(float));
        file.read(reinterpret_cast<char *>(&normal_z), sizeof(float));
        file.read(reinterpret_cast<char *>(&v1_x), sizeof(float));
        file.read(reinterpret_cast<char *>(&v1_y), sizeof(float));
        file.read(reinterpret_cast<char *>(&v1_z), sizeof(float));
        file.read(reinterpret_cast<char *>(&v2_x), sizeof(float));
        file.read(reinterpret_cast<char *>(&v2_y), sizeof(float));
        file.read(reinterpret_cast<char *>(&v2_z), sizeof(float));
        file.read(reinterpret_cast<char *>(&v3_x), sizeof(float));
        file.read(reinterpret_cast<char *>(&v3_y), sizeof(float));
        file.read(reinterpret_cast<char *>(&v3_z), sizeof(float));

        file.seekg(ABC_SIZE, std::ios_base::cur);

        float scale{70.0f}; // Scale factor for the STL model
        float offsetX{0.0f}; // X-axis offset
        float offsetY{70.0f}; // Y-axis offset
        float offsetZ{70.0f}; // Z-axis offset

        auto triangle = Triangle3(Vector3(v1_y * scale + offsetX, v1_x * scale + offsetY, v1_z * scale + offsetZ),
                                  Vector3(v2_y * scale + offsetX, v2_x * scale + offsetY, v2_z * scale + offsetZ),
                                  Vector3(v3_y * scale + offsetX, v3_x * scale + offsetY, v3_z * scale + offsetZ));

        triangle.n = normalize(Vector3(normal_y, normal_x, normal_z) * -1.0f);

        // Triangle settings
        triangle.color = color, triangle.roughness = roughness;
        triangle.emissivity = emissivity;
        triangle.transparency = transparency;

        SceneObject.addObject()

        objects.push_back(std::make_shared<Triangle3>(triangle));
    }
    return objects;
}
