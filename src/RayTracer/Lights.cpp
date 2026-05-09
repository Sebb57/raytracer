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
#include <functional>
#include <random>
#include <thread>
#include "constants.hpp"
#include <atomic>

namespace {

std::atomic<bool> cameraMoved;

}

void RayTracer::setCameraMoving(bool moved)
{
    cameraMoved.store(moved, std::memory_order_relaxed);
}

static std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0> OptimizedRand()
{
    uint32_t seed = std::hash<std::thread::id>{}(std::this_thread::get_id());

    return std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0>(seed);
}

Math::Vector3D randomInSphere()
{
    thread_local auto lce = OptimizedRand();
    double invMax = 1.0 / lce.max();
    double x, y, z;

    do {
        x = (double)(lce()) * invMax * 2.0 - 1.0;
        y = (double)(lce()) * invMax * 2.0 - 1.0;
        z = (double)(lce()) * invMax * 2.0 - 1.0;
    } while (x * x + y * y + z * z > 1.0);

    return Math::Vector3D(x, y, z);
}

RayTracer::Color RayTracer::DirectLight::compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const
{
    int lightSamples = cameraMoved.load(std::memory_order_relaxed) ? 1 : LIGHTSAMPLES;
    const RayTracer::Color mixedColor = RayTracer::Color::mixColor(hit.color, this->_color);
    const Math::Point3D shadowOrigin = hit.point + hit.normal * 1e-4;
    double visibleLight = 0.0;

    for (int i = 0; i < lightSamples; i++) {
        const Math::Vector3D randOffset = randomInSphere() * this->_radius;
        const Math::Vector3D toLight(
            this->_pos.x + randOffset.x - hit.point.x,
            this->_pos.y + randOffset.y - hit.point.y,
            this->_pos.z + randOffset.z - hit.point.z
        );
        const double distSquared = toLight.dot(toLight);

        if (distSquared <= 0.0)
            continue;

        const double distToLight = std::sqrt(distSquared);
        const Math::Vector3D lightDirection = toLight * (1.0 / distToLight);

        const double nDotL = std::max(0.0, hit.normal.dot(lightDirection));
        if (nDotL <= 0.0)
            continue;

        Ray shadowRay;
        shadowRay.origin = shadowOrigin;
        shadowRay.direction = lightDirection;

        HitRecord shadowHit;
        bool occluded = bvh.hits(shadowRay, 1e-4, distToLight, shadowHit);

        if (occluded && shadowHit.color.material.type == RayTracer::GLASS)
            occluded = false;

        for (IShape* shape : infiniteShapes) {
            if (occluded)
                break;
            HitRecord infiniteHit;

            if (shape->hits(shadowRay, 1e-4, distToLight, infiniteHit)) {
                if (infiniteHit.color.material.type == RayTracer::GLASS)
                    continue;
                occluded = true;
                break;
            }
        }
        if (!occluded)
            visibleLight += nDotL;
    }

    return mixedColor * (this->_intensity * (visibleLight / lightSamples));
}

RayTracer::Color RayTracer::AmbientLight::compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const
{
    (void)infiniteShapes;
    (void)bvh;
    return RayTracer::Color::mixColor(hit.color, this->_color) * this->_intensity;
}
