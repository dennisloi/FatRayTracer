cmake_minimum_required(VERSION 3.28)
project(FatRayTracer LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)



include(FetchContent)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# Automatically find all header files in src/core
file(GLOB CORE_HEADERS src/core/*.h)
# Automatically find all source files in src/core
file(GLOB CORE_SOURCES src/core/*.cpp)

# Automatically find all header files in src/platform
file(GLOB PLATFORM_HEADERS src/platform/*.h)
# Automatically find all source files in src/platform
file(GLOB PLATFORM_SOURCES src/platform/*.cpp)

# Automatically find all header files in src/rendering
file(GLOB RENDER_HEADERS src/rendering/*.h)
# Automatically find all source files in src/rendering
file(GLOB RENDER_SOURCES src/rendering/*.cpp)


# Add main.cpp and the core sources to the executable
add_executable(FatRayTracer src/application/main.cpp ${CORE_SOURCES} ${RENDER_SOURCES} ${PLATFORM_SOURCES}
        src/scene/SceneObject.h
        src/application/scene_suzanne.cpp
        src/application/scene_suzanne.h
        src/rendering/raytracing/Render.h
        src/rendering/raytracing/Render.cpp
        src/scene/Camera.cpp
        src/assets/StlLoader.cpp
        src/assets/StlLoader.h
        src/rendering/common/PixelBuffer.cpp
        src/scene/Scene.cpp
        src/scene/Scene.h
        src/geometry/Sphere.cpp
        src/geometry/Mesh3.cpp
        src/geometry/Mesh3.h
        src/materials/Material.cpp
        src/materials/Material.h
        src/materials/Material.h
        src/core/Transform.cpp
        src/core/Transform.h
        src/geometry/Triangle.cpp
        src/rendering/raytracing/Intersection.cpp
        src/rendering/raytracing/Intersection.h
        src/rendering/raytracing/HitRecord.h
        src/rendering/raytracing/Scattering.cpp
        src/rendering/raytracing/Scattering.h
)

# Specify the include directories
target_include_directories(FatRayTracer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(FatRayTracer PRIVATE sfml-graphics)
target_compile_features(FatRayTracer PRIVATE cxx_std_20)

if(WIN32)
    add_custom_command(
        TARGET FatRayTracer
        COMMENT "Copy OpenAL DLL"
        PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy ${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll $<TARGET_FILE_DIR:FatRayTracer>
        VERBATIM)
endif()
