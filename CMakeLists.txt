cmake_minimum_required(VERSION 3.16)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

set(COMPILE_FLAGS
    -Wall
    -Wextra
    -Werror
    -Ofast
    -flto=auto
    -march=native
)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    list(APPEND COMPILE_FLAGS -ggdb3)
endif()

set(RAYTRACER_COMMON_SOURCES
    src/RayTracer/Engine.cpp
    src/RayTracer/Camera.cpp
    src/DynamicLibrary.cpp
    src/Graphics/CreationPanel.cpp
    src/Graphics/SFML.cpp
    src/Graphics/ShapePreview.cpp
    src/Math/Vector3D.cpp
    src/Math/Point3D.cpp
    src/RayTracer/Color.cpp
    src/RayTracer/Shapes/AShape.cpp
    src/RayTracer/BVH/AABB.cpp
    src/RayTracer/BVH/BVH.cpp
    src/RayTracer/Ray.cpp
    src/RayTracer/Lights/direct.cpp
    src/RayTracer/Lights/ambiants.cpp
    src/RayTracer/Lights/point.cpp
    src/RayTracer/Lights/utils.cpp
    src/utils/Utils.cpp
    src/utils/Parser.cpp
)

set(RAYTRACER_SHAPE_TARGETS
    raytracer_shape_sphere
    raytracer_shape_plane
    raytracer_shape_infinite_cone
    raytracer_shape_infinite_cylinder
    raytracer_shape_cone
    raytracer_shape_cylinder
    raytracer_shape_torus
    raytracer_shape_tanglecube
)

add_library(raytracer_shape_common STATIC
    ${RAYTRACER_COMMON_SOURCES}
)

target_include_directories(raytracer_shape_common PUBLIC include)

target_compile_options(raytracer_shape_common PRIVATE
    ${COMPILE_FLAGS}
)

add_library(raytracer_shape_sphere SHARED
    src/RayTracer/Shapes/Sphere.cpp
)

add_library(raytracer_shape_plane SHARED
    src/RayTracer/Shapes/Plane.cpp
)

add_library(raytracer_shape_infinite_cone SHARED
    src/RayTracer/Shapes/InfiniteCone.cpp
)

add_library(raytracer_shape_infinite_cylinder SHARED
    src/RayTracer/Shapes/InfiniteCylinder.cpp
)

add_library(raytracer_shape_cone SHARED
    src/RayTracer/Shapes/Cone.cpp
)

add_library(raytracer_shape_cylinder SHARED
    src/RayTracer/Shapes/Cylinder.cpp
)

add_library(raytracer_shape_torus SHARED
    src/RayTracer/Shapes/Torus.cpp
)

add_library(raytracer_shape_tanglecube SHARED
    src/RayTracer/Shapes/TangleCube.cpp
)

foreach(shape_target IN LISTS RAYTRACER_SHAPE_TARGETS)
    target_include_directories(${shape_target} PUBLIC include)
    target_compile_options(${shape_target} PRIVATE
        ${COMPILE_FLAGS}
    )
    target_link_libraries(${shape_target} PRIVATE raytracer_shape_common)
    set_target_properties(${shape_target} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/plugins
    )
endforeach()

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_options(${PROJECT_NAME} PRIVATE
    ${COMPILE_FLAGS}
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    raytracer_shape_common
    dl
    sfml-graphics
    sfml-window
    sfml-system
    config++
)
