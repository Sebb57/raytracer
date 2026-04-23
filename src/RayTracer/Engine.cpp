/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.cpp
*/

#include "Graphics/SFML.hpp"
#include "RayTracer/Engine.hpp"
#include "RayTracer/Plane.hpp"
#include "RayTracer/Sphere.hpp"
#include <limits>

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
        RayTracer::Color(255, 140, 120, 255),
        0.7
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(0.0, -0.3, -4.3),
        RayTracer::Color(120, 180, 255, 255),
        0.7
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(0.0, 2.6, -4.3),
        RayTracer::Color(255, 0, 255, 255),
        2.0
    ));
    this->_shapes.push_back(std::make_unique<RayTracer::Plane>(
        Math::Point3D(0.0, -1.0, 0.0),
        Math::Vector3D(0.0, 1.0, 0.0),
        RayTracer::Color(255, 255, 255, 255)
    ));

    this->_lights.push_back(std::make_unique<RayTracer::DirectLight>(
        Math::Point3D(5.0, 5.0, 2.0),
        1.0,
        RayTracer::Color(255, 210, 170, 255)
    ));
}

void RayTracer::Engine::start()
{
    RayTracer::AmbientLight ambient(0.22, RayTracer::Color(255, 255, 255, 255));

    for (unsigned int y = 0; y < this->_graphic->getHeight(); y++) {
        for (unsigned int x = 0; x < this->_graphic->getWidth(); x++) {
            double u = static_cast<double>(x) / static_cast<double>(this->_graphic->getWidth() - 1);
            double v = static_cast<double>(y) / static_cast<double>(this->_graphic->getHeight() - 1);
            RayTracer::Ray ray = this->_camera->ray(u, v);
            RayTracer::HitRecord closest;
            double closestT = std::numeric_limits<double>::max();
            bool hitSomething = false;

            for (const auto& shape : this->_shapes) {
                RayTracer::HitRecord rec;

                if (shape->hits(ray, rec) && rec.t < closestT) {
                    closestT = rec.t;
                    closest = rec;
                    hitSomething = true;
                }
            }
            if (!hitSomething)
                continue;
            RayTracer::Color color = ambient.shade(closest, this->_lights);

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
