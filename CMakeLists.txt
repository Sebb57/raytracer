cmake_minimum_required(VERSION 3.16)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(MAGICKXX REQUIRED IMPORTED_TARGET Magick++)

set(RAYTRACER_COMMON_SOURCES
    src/Math/Vector3D.cpp
    src/Math/Point3D.cpp
    src/RayTracer/Color.cpp
    src/RayTracer/AShape.cpp
    src/RayTracer/AABB.cpp
    src/RayTracer/BVH.cpp
    src/RayTracer/Ray.cpp
    src/RayTracer/Rectangle3D.cpp
    src/RayTracer/Sphere.cpp
    src/RayTracer/Cylinder.cpp
    src/RayTracer/Torus.cpp
    src/RayTracer/Lights/direct.cpp
    src/RayTracer/Lights/ambiants.cpp
    src/RayTracer/Lights/point.cpp
    src/RayTracer/Lights/fluctuating.cpp
    src/RayTracer/Lights/utils.cpp
    src/utils/Utils.cpp
)

set(RAYTRACER_SHAPE_TARGETS
    raytracer_shape_sphere
    raytracer_shape_plane
    raytracer_shape_infinite_cone
    raytracer_shape_cone
    raytracer_shape_cylinder
    raytracer_shape_torus
)

add_library(raytracer_shape_common STATIC
    ${RAYTRACER_COMMON_SOURCES}
)

target_include_directories(raytracer_shape_common PUBLIC include)

target_compile_options(raytracer_shape_common PRIVATE
    -Wall
    -Wextra
    -Werror
    -ggdb3 # debug
    -Ofast
    -flto
    -march=native
)

target_link_libraries(raytracer_shape_common PUBLIC
    PkgConfig::MAGICKXX
)

add_library(raytracer_shape_sphere SHARED
    src/RayTracer/Sphere.cpp
)

add_library(raytracer_shape_plane SHARED
    src/RayTracer/Plane.cpp
)

add_library(raytracer_shape_infinite_cone SHARED
    src/RayTracer/InfiniteCone.cpp
)

add_library(raytracer_shape_cone SHARED
    src/RayTracer/Cone.cpp
)

add_library(raytracer_shape_cylinder SHARED
    src/RayTracer/Cylinder.cpp
)

add_library(raytracer_shape_torus SHARED
    src/RayTracer/Torus.cpp
)

foreach(shape_target IN LISTS RAYTRACER_SHAPE_TARGETS)
    target_include_directories(${shape_target} PUBLIC include)
    target_compile_options(${shape_target} PRIVATE
        -Wall
        -Wextra
        -Werror
        -ggdb3 # debug
        -Ofast
        -flto
        -march=native
    )
    target_link_libraries(${shape_target} PRIVATE raytracer_shape_common)
    set_target_properties(${shape_target} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/plugins
    )
endforeach()

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/DynamicLibrary.cpp
    src/raytracer.cpp
    src/Graphics/SFML.cpp
    src/RayTracer/Camera.cpp
    src/RayTracer/Engine.cpp
    src/RayTracer/Rectangle3D.cpp
    src/utils/Parser.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Werror
    -ggdb3 # debug
    -Ofast
    -flto
    -march=native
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
