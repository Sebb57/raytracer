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
    int samples = 16;
    RayTracer::Color result(0, 0, 0, 255);

    for (int i = 0; i < samples; i++) {
        Math::Vector3D lightSample;
        Math::Vector3D L = Math::Vector3D(lightSample.x - hit.point.x, lightSample.y - hit.point.y, lightSample.z - hit.point.z);

        double len = L.length();
        L /= len;

        double nDotL = std::max(0.0, hit.normal.dot(L));

        Ray shadowRay;
        shadowRay.origin = hit.point + hit.normal * 1e-4;
        shadowRay.direction = L;

        bool occluded = false;
        for (auto& shape : scene) {
            HitRecord shadowHit;
            if (shape->hits(shadowRay, shadowHit)) {
                if (shadowHit.t > 0.0 && shadowHit.t < len) {
                    occluded = true;
                    break;
                }
            }
        }
        if (!occluded)
            result += RayTracer::Color::mixColor(hit.color, this->_color) * (this->_intensity * nDotL);
    }
    result.r /= samples;
    result.g /= samples;
    result.b /= samples;
    return result;
}

RayTracer::Color RayTracer::AmbientLight::compute(const HitRecord& hit, const std::vector<std::unique_ptr<IShape>> &scene) const
{
    (void)scene;
    return RayTracer::Color::mixColor(hit.color, this->_color) * this->_intensity;
}
