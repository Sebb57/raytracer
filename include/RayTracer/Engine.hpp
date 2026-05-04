/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.hpp
*/

#pragma once
#ifndef ENGINE_HPP_
    #define ENGINE_HPP_

#include "Graphics/IGraphic.hpp"
#include "DynamicLibrary.hpp"
#include "RayTracer/Camera.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <memory>
#include <vector>

namespace RayTracer {

class Engine {
    typedef IShape *(*ShapeFactory)(const ShapeParameters&);

    std::unique_ptr<IGraphic> _graphic;
    std::unique_ptr<Camera> _camera;
    std::vector<std::unique_ptr<DynamicLibrary>> _shapeLibraries;
    std::vector<std::unique_ptr<IShape>> _shapes;
    std::vector<std::unique_ptr<ILight>> _lights;

    DynamicLibrary& loadShapeLibrary(const std::string& path);
    std::unique_ptr<IShape> instantiateShape(const std::string& path, const ShapeParameters& parameters);

    public:
        Engine();
        ~Engine() = default;

        void start();
        void display();
        void handleEvent(RayTracer::Event &event);
};

}

#endif /* ENGINE_HPP_ */
