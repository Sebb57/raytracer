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
#include "RayTracer/Camera.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include <memory>
#include <vector>

namespace RayTracer {

class Engine {
    std::unique_ptr<IGraphic> _graphic;
    std::unique_ptr<Camera> _camera;
    std::vector<std::unique_ptr<IShape>> _shapes;
    std::vector<std::unique_ptr<DirectLight>> _lights; // TODO: change to ILight when merge is done
    std::unique_ptr<AmbientLight> _ambient; // TODO: remove this when above is done

    public:
        Engine();
        ~Engine() = default;

        void start();
        void display();

};

}

#endif /* ENGINE_HPP_ */
