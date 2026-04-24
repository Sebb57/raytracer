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
#include <random>

Math::Vector3D randomInSphere()
{
    static std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0> lce;
    double x, y, z;
    do {
        x = (double)lce() / (double)lce.max() * 2.0 - 1.0;
        y = (double)lce() / (double)lce.max() * 2.0 - 1.0;
        z = (double)lce() / (double)lce.max() * 2.0 - 1.0;
    } while (x*x + y*y + z*z > 1.0);

    return Math::Vector3D(x, y, z);
}

RayTracer::Color RayTracer::DirectLight::compute(const HitRecord& hit, const std::vector<std::unique_ptr<IShape>> &scene) const
{
    int samples = 254;
    RayTracer::Color result(0, 0, 0, 255);
    const double radius = this->_radius;

    for (int i = 0; i < samples; i++) {
        Math::Vector3D randOffset = randomInSphere() * radius;
        Math::Vector3D lightPos = Math::Vector3D(this->_pos.x + randOffset.x, this->_pos.y + randOffset.y, this->_pos.z + randOffset.z);

        Math::Vector3D L = Math::Vector3D(lightPos.x - hit.point.x, lightPos.y - hit.point.y, lightPos.z - hit.point.z);
        double distToLight = L.length();
        L /= distToLight;

        double nDotL = std::max(0.0, hit.normal.dot(L));
        if (nDotL <= 0.0)
            continue;

        Ray shadowRay;
        shadowRay.origin = hit.point + hit.normal * 1e-4;
        shadowRay.direction = L;

        bool occluded = false;
        for (auto &shape : scene) {
            HitRecord shadowHit;
            if (shape->hits(shadowRay, shadowHit)) {
                if (shadowHit.t > 0.0 && shadowHit.t < distToLight) {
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
