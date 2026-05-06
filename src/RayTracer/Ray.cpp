/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.cpp
*/

#include "RayTracer/Ray.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "Utils.hpp"
#include <cfloat>

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}

RayTracer::Color RayTracer::Ray::computeLights(const RayTracer::HitRecord &hit, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights)
{
    RayTracer::Color color;

    for (const auto &light : lights)
        color += light->compute(hit, scene);
    return color;
}

RayTracer::Color RayTracer::Ray::traceRay(const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    if (depth <= 0)
        return RayTracer::Color(0, 0, 0, 255, RayTracer::PLAIN);
    RayTracer::HitRecord closest;
    double closestT = DBL_MAX;
    bool hitSomething = false;

    for (const auto& shape : scene) {
        RayTracer::HitRecord rec;
        if (shape->hits(*this, rec) && rec.t < closestT) {
            closestT = rec.t;
            closest = rec;
            hitSomething = true;
        }
    }

    if (!hitSomething) {
        Math::Vector3D dir = this->direction.normalize();
        double t = 0.5 * (dir.y + 1.0);

        RayTracer::Color skyBottom(82, 205, 217, 255, RayTracer::PLAIN);
        RayTracer::Color skyTop(255, 255, 255, 255, RayTracer::PLAIN);

        RayTracer::Color result;
        result.r = ((1 - t) * skyBottom.r + t * skyTop.r);
        result.g = ((1 - t) * skyBottom.g + t * skyTop.g);
        result.b = ((1 - t) * skyBottom.b + t * skyTop.b);
        result.a = 255;
        return result;
    }

    if (closest.color.material.type == RayTracer::MIRROR) {
        Math::Vector3D n = closest.normal.normalize();
        Math::Vector3D d = this->direction.normalize();
        Math::Vector3D reflDir = this->reflect(d, n);
        RayTracer::Ray reflRay(closest.point + n * 1e-4, reflDir);
        RayTracer::Color reflected = reflRay.traceRay(scene, lights, depth - 1);
        return reflected;
    }
    if (closest.color.material.type == RayTracer::GLASS) {
        // TODO: handle light refraction
    }
    return this->computeLights(closest, scene, lights);
}
