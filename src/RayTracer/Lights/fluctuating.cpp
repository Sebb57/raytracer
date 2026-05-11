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
#include <iostream>
#include <random>
#include <thread>
#include "constants.hpp"

RayTracer::Color RayTracer::FluctuatingLight::compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const
{
    int lightSamples = isCameraMoving() ? 1 : LIGHTSAMPLES;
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
            visibleLight += nDotL / std::max(distSquared, 1e-6);
    }

    double rawTime = std::chrono::duration<double>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
    // Keeps t between 0 and 10 seconds to maintain precision
    double time = std::fmod(rawTime, 10.0); 
    // time %= 20;
    // float t = 1 - (1 / time);
    // std::cout << time << std::endl;
    // std::cout << this->_func(time) << std::endl;
    // double pulse = this->_func(time);
    // pulse *= pulse;
    // return mixedColor * ((this->_intensity * pulse ) * (visibleLight / lightSamples));
    double pulse = this->_func(time);

    // stronger non-linear response
    pulse = pulse * pulse;

    // energy conservation-style scaling
    double emittedPower = _intensity * (0.4 + 1.6 * pulse);

    double attenuation = visibleLight / lightSamples;

    return mixedColor * emittedPower * attenuation;
}
