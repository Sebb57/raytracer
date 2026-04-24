/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Lights.cpp
*/

#include "RayTracer/Lights.hpp"
#include "RayTracer/IShape.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <cmath>

RayTracer::Color RayTracer::DirectLight::compute(const HitRecord& hit, const std::vector<std::unique_ptr<IShape>> &scene) const
{
    Math::Vector3D L = this->_pos - hit.point;
    double len = L.length();

    if (len == 0.0)
        return RayTracer::Color(0.0, 0.0, 0.0, 255);
    L /= len;
    double nDotL = hit.normal.dot(L);
    if (nDotL < 0.0)
        nDotL = 0.0;

    Ray shadowRay;
    shadowRay.origin = hit.point + hit.normal * 1e-4;
    shadowRay.direction = L;
    for (auto& shape : scene) {
        HitRecord shadowHit;
        if (shape->hits(shadowRay, shadowHit)) {
            if (shadowHit.t > 0.0 && shadowHit.t < len) {
                return RayTracer::Color(0, 0, 0, 255);
            }
        }
    }
    return RayTracer::Color::mixColor(hit.color, this->_color) * (this->_intensity * nDotL);
}

RayTracer::Color RayTracer::AmbientLight::compute(const HitRecord& hit, const std::vector<std::unique_ptr<IShape>> &scene) const
{
    (void)scene;
    return RayTracer::Color::mixColor(hit.color, this->_color) * this->_intensity;
}
