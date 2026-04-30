cmake_minimum_required(VERSION 3.16)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# add_library(raytracer_sphere SHARED
#     src/RayTracer/Sphere.cpp
# )

# target_include_directories(raytracer_sphere PUBLIC include)

# target_compile_options(raytracer_sphere PRIVATE
#     -Wall
#     -Wextra
#     -Werror
# )

# set_target_properties(raytracer_sphere PROPERTIES
#     LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/plugins
# )

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/raytracer.cpp
    src/Graphics/SFML.cpp
    src/Math/Vector3D.cpp
    src/Math/Point3D.cpp
    src/RayTracer/Color.cpp
    src/RayTracer/Camera.cpp
    src/RayTracer/Cone.cpp
    src/RayTracer/Engine.cpp
    src/RayTracer/Lights.cpp
    src/RayTracer/Plane.cpp
    src/RayTracer/Ray.cpp
    src/RayTracer/Rectangle3D.cpp
    src/RayTracer/Sphere.cpp
    src/RayTracer/AShape.cpp

    src/RayTracer/Cylinder.cpp
    src/utils/Utils.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Werror
    -Ofast
    -flto
    -march=native
    -ffast-math #opti mais à retirer si resultat pas précis
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)
