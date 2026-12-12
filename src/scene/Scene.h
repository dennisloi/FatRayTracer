#pragma once
#include <memory>
#include <concepts>

#include "Camera.h"
#include "scene/SceneObject.h"

class Scene {
    public:
        Scene (Camera3);

        Camera3 camera;

        // TODO: A camera is needed for constructing the object?
        template<std::derived_from<SceneObject> T>
        void addObject(const T& object) {
            objects.push_back(std::make_shared<T>(object));
        }

        void removeObject(const SceneObject& object);

    private:
        std::vector<std::shared_ptr<SceneObject>> objects;

};