/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** main.cpp
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include "RayTracer/Color.hpp"
#include <cmath>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <memory>

int main(void)
{
    const int width = 800;
    const int height = 800;
    sf::RenderWindow window(sf::VideoMode(width, height), "Raytracer");

    RayTracer::Camera cam(
        Math::Point3D(0.0, 0.2, 1.5),
        Math::Vector3D(-6.0, 18.0, 0.0),
        80.0,
        static_cast<double>(width) / static_cast<double>(height)
    );
    std::vector<std::unique_ptr<RayTracer::IShape>> scene;
    std::vector<std::unique_ptr<RayTracer::ILight>> directLights;
    std::vector<std::unique_ptr<RayTracer::ILight>> ambiantLights;

    scene.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(-1.2, 0.0, -3.0),
        RayTracer::Color(255, 140, 120, 255, RayTracer::PLAIN),
        0.7
    ));
    scene.push_back(std::make_unique<RayTracer::Sphere>(
        Math::Point3D(0.0, -0.3, -4.3),
        RayTracer::Color(120, 180, 255, 255, RayTracer::PLAIN),
        0.7
    ));
    // scene.push_back(std::make_unique<RayTracer::Sphere>(
    //     Math::Point3D(0.0, 2.6, -4.3),
    //     RayTracer::Color(255, 0, 255, 255, RayTracer::PLAIN),
    //     2.0
    // ));
    scene.push_back(std::make_unique<RayTracer::Plane>(
        Math::Point3D(0.0, -1.0, 0.0),
        Math::Vector3D(0.0, 1.0, 0.0),
        RayTracer::Color(220, 215, 200, 255, RayTracer::PLAIN)
    ));


    directLights.push_back(std::make_unique<RayTracer::DirectLight>(
        1.0,
        RayTracer::Color(255, 210, 170, 255, RayTracer::PLAIN),
        Math::Point3D(5.0, 5.0, 2.0)
    ));
    ambiantLights.push_back(std::make_unique<RayTracer::AmbientLight>(
        0.22,
        RayTracer::Color(170, 190, 255, 255)
    ));

    sf::Image image;
    image.create(width, height, sf::Color::Black);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double u = static_cast<double>(x) / static_cast<double>(width - 1);
            double v = static_cast<double>(y) / static_cast<double>(height - 1);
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
            RayTracer::Color color;
            for (auto& ambiant : ambiantLights)
                color += ambiant->compute(closest);
            for (auto& direct : directLights)
                color += direct->compute(closest);

            image.setPixel(
                x,
                y,
                sf::Color(std::clamp(color.r, 0., 255.), std::clamp(color.g, 0., 255.), std::clamp(color.b, 0., 255.), color.a )
            );
        }
    }
    sf::Texture texture;
    texture.loadFromImage(image);
    sf::Sprite sprite(texture);
    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q))
                window.close();
        window.clear();
        window.draw(sprite);
        window.display();
    }
    return 0;
}
