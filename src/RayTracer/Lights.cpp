/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Lights.cpp
*/

#include "RayTracer/Lights.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"

double RayTracer::DirectLight::compute(const HitRecord& hit)
{
    Math::Vector3D L = this->pos - hit.point;
    double len = L.length();

    if (len == 0.0)
        return 0.0;
    L /= len;
    double nDotL = hit.normal.dot(L);

    if (nDotL < 0.0)
        nDotL = 0.0;
    return this->intensity * nDotL;
}

RayTracer::Color RayTracer::AmbientLight::shade(const HitRecord& hit, const std::vector<std::unique_ptr<DirectLight>>& lights)
{
    Color color = RayTracer::Color::mixColor(hit.color, this->color) * this->intensity;

    for (const auto& light : lights)
        color += RayTracer::Color::mixColor(hit.color, light->color) * light->compute(hit);
    return color;
}
