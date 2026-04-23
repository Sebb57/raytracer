/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** main.cpp
*/

#include "Graphics/SFML.hpp"
#include "Math.hpp"
#include "RayTracer.hpp"
#include <cmath>
#include <iostream>

int main(void)
{
    RayTracer::SFML sfml("Raytracer");

    RayTracer::Camera cam(
        Math::Point3D(0.0, 0.2, 1.5),
        Math::Vector3D(-6.0, 18.0, 0.0),
        80.0,
        static_cast<double>(sfml.getWidth()) / static_cast<double>(sfml.getHeight())
    );
    RayTracer::AmbientLight ambient(0.22, RayTracer::Color(255, 255, 255, 255));
    std::vector<std::unique_ptr<RayTracer::IShape>> scene;
    std::vector<std::unique_ptr<RayTracer::DirectLight>> lights;

    scene.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(-1.2, 0.0, -3.0),
        RayTracer::Color(255, 140, 120, 255),
        0.7
    ));
    scene.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(0.0, -0.3, -4.3),
        RayTracer::Color(120, 180, 255, 255),
        0.7
    ));
    scene.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(0.0, 2.6, -4.3),
        RayTracer::Color(255, 0, 255, 255),
        2.0
    ));
    scene.push_back(std::make_unique<RayTracer::Plane>(
        Math::Point3D(0.0, -1.0, 0.0),
        Math::Vector3D(0.0, 1.0, 0.0),
        RayTracer::Color(255, 255, 255, 255)
    ));

    lights.push_back(std::make_unique<RayTracer::DirectLight>(
        Math::Point3D(5.0, 5.0, 2.0),
        1.0,
        RayTracer::Color(255, 210, 170, 255)
    ));

    for (unsigned int y = 0; y < sfml.getHeight(); y++) {
        for (unsigned int x = 0; x < sfml.getWidth(); x++) {
            double u = static_cast<double>(x) / static_cast<double>(sfml.getWidth() - 1);
            double v = static_cast<double>(y) / static_cast<double>(sfml.getHeight() - 1);
            RayTracer::Ray ray = cam.ray(u, v);
            RayTracer::HitRecord closest;
            double closestT = 1e30;
            bool hitSomething = false;

            for (const auto& shape : scene) {
                RayTracer::HitRecord rec;

                if (shape->hits(ray, rec) && rec.t < closestT) {
                    closestT = rec.t;
                    closest = rec;
                    hitSomething = true;
                }
            }
            if (!hitSomething)
                continue;
            RayTracer::Color color = ambient.shade(closest, lights);

            sfml.drawPixel(x, y, color);
        }
    }

    while (sfml.isOpen()) {
        RayTracer::Event event;

        while (sfml.pollEvent(event)) {
            if (event.type == RayTracer::Event::Type::Closed || (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Escape)) {
                sfml.close();
                break;
            }
            if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::S)
                sfml.savePPM("tkt");
        }
        sfml.display();
    }
    return 0;
}
