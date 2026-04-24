/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.cpp
*/

#include "Graphics/SFML.hpp"
#include "RayTracer/Engine.hpp"
#include "RayTracer/Lights.hpp"
#include "RayTracer/Plane.hpp"
#include "RayTracer/Sphere.hpp"
#include "RayTracer/Cylinder.hpp"
#include "constants.hpp"
#include <limits>
#include <memory>

RayTracer::Engine::Engine()
{
    this->_graphic = std::make_unique<SFML>("Raytracer");

    this->_camera = std::make_unique<Camera>(
        Math::Point3D(0.0, 0.2, 1.5),
        Math::Vector3D(-6.0, 18.0, 0.0),
        80.0,
        static_cast<double>(this->_graphic->getWidth()) / static_cast<double>(this->_graphic->getHeight())
    );

    // TODO: remove this when file parser is done
    this->_shapes.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(-1.2, 0.0, -3.0),
        RayTracer::Color(255, 140, 120, 255, RayTracer::MIRROR),
        0.7
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(1.0, -0, -3.0),
        RayTracer::Color(0, 0, 255, 255, RayTracer::PLAIN),
        0.7
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(-3.0, 0, -3.0),
        RayTracer::Color(120, 180, 255, 255, RayTracer::PLAIN),
        0.7
    ));
     this->_shapes.push_back(std::make_unique<RayTracer::Cylinder>(
        Math::Point3D(-2.5, 0.5, -3.0),
        RayTracer::Color(255, 0, 0, 255, RayTracer::PLAIN),
        Math::Vector3D(1.0, 1.0, 3.0),
        1.8,
        0.6
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Plane>(
        Math::Point3D(0.0, -1.0, 0.0),
        Math::Vector3D(0.0, 1.0, 0.0),
        RayTracer::Color(25, 219, 55, 255, RayTracer::PLAIN)
    ));

    this->_lights.push_back(std::make_unique<RayTracer::DirectLight>(
        1,
        RayTracer::Color(255, 210, 170, 255, MaterialType::MIRROR),
        Math::Point3D(5.0, 5.0, 2.0)
    ));

    this->_lights.push_back(std::make_unique<RayTracer::AmbientLight>(
        1,
        RayTracer::Color(0, 0, 255, 255)
    ));
}

void RayTracer::Engine::start()
{
    for (unsigned int y = 0; y < this->_graphic->getHeight(); y++) {
        for (unsigned int x = 0; x < this->_graphic->getWidth(); x++) {
            double u = static_cast<double>(x) / static_cast<double>(this->_graphic->getWidth() - 1);
            double v = static_cast<double>(y) / static_cast<double>(this->_graphic->getHeight() - 1);

            RayTracer::Ray ray = this->_camera->ray(u, v);
            RayTracer::Color color = ray.traceRay(this->_shapes, this->_lights, RAYDEPTH);

            this->_graphic->drawPixel(x, y, color);
        }
    }
}

void RayTracer::Engine::display()
{
    while (this->_graphic->isOpen()) {
        RayTracer::Event event;

        while (this->_graphic->pollEvent(event)) {
            if (event.type == RayTracer::Event::Type::Closed || (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Escape)) {
                this->_graphic->close();
                break;
            }
            if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::S)
                this->_graphic->savePPM("test");
        }
        this->_graphic->display();
    }
}
