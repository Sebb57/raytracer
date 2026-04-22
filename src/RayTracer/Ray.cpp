/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.cpp
*/

#include "RayTracer/Ray.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "Utils.hpp"
#include <cfloat>

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}

RayTracer::Color RayTracer::Ray::computeLights(const RayTracer::HitRecord &hit, const std::vector<std::unique_ptr<RayTracer::ILight>> &directLights, const std::vector<std::unique_ptr<RayTracer::ILight>> &ambiantLights)
{
    RayTracer::Color color;

    for (const auto &ambiant : ambiantLights)
        color += ambiant->compute(hit);
    for (const auto &direct : directLights)
        color += direct->compute(hit);
    return color;
}

RayTracer::Color RayTracer::Ray::traceRay(const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &directLights, const std::vector<std::unique_ptr<RayTracer::ILight>> &ambiantLights, int depth)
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
    if (!hitSomething)
        return RayTracer::Color(82, 205, 217, 255, RayTracer::PLAIN);

    RayTracer::Color local = this->computeLights(closest, directLights, ambiantLights);

    if (closest.color.material == RayTracer::MIRROR) {
        Math::Vector3D n = closest.normal.normalize();
        Math::Vector3D d = this->direction.normalize();
        Math::Vector3D reflDir = this->reflect(d, n);
        RayTracer::Ray reflRay(closest.point + n * 1e-4, reflDir);
        RayTracer::Color reflected = reflRay.traceRay(scene, directLights, ambiantLights, depth - 1);
        return reflected;
    }
    return local;
}
