/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Lights.cpp
*/

#include "RayTracer/Lights.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"

RayTracer::Color RayTracer::DirectLight::compute(const HitRecord& hit)
{
    Math::Vector3D L = this->_pos - hit.point;
    double len = L.length();

    if (len == 0.0)
        return RayTracer::Color(0.0, 0.0, 0.0, 255);
    L /= len;
    double nDotL = hit.normal.dot(L);

    if (nDotL < 0.0)
        nDotL = 0.0;
    return RayTracer::Color::mixColor(hit.color, this->_color) * (this->_intensity * nDotL);
}

RayTracer::Color RayTracer::AmbientLight::compute(const HitRecord& hit)
{
    Color color = RayTracer::Color::mixColor(hit.color, this->_color) * this->_intensity;

    // for (const auto& light : lights)
    //     color += RayTracer::Color::mixColor(hit.color, light->color) * light->compute(hit);
    return color;
}
