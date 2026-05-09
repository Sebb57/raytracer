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

namespace {

bool hitScene(const RayTracer::Ray& ray, const std::vector<RayTracer::IShape*>& infiniteShapes,
    const RayTracer::BVH& bvh, double tMin, double tMax,RayTracer::HitRecord& closestHit)
{
    bool hitSomething = bvh.hits(ray, tMin, tMax, closestHit);
    double closestT = tMax;

    if (hitSomething)
        closestT = closestHit.t;

    for (RayTracer::IShape* shape : infiniteShapes) {
        RayTracer::HitRecord rec;

        if (shape->hits(ray, tMin, closestT, rec)) {
            closestT = rec.t;
            closestHit = rec;
            hitSomething = true;
        }
    }
    return hitSomething;
}

}

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}

RayTracer::Color RayTracer::Ray::computeLights(const RayTracer::HitRecord &hit, const std::vector<RayTracer::IShape*> &infiniteShapes,
    const RayTracer::BVH& bvh, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights)
{
    RayTracer::Color color;

    for (const auto &light : lights)
        color += light->compute(hit, infiniteShapes, bvh);
    return color;
}

RayTracer::Color RayTracer::Ray::traceRay(const std::vector<RayTracer::IShape*> &infiniteShapes, const RayTracer::BVH& bvh,
    const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    if (depth <= 0)
        return RayTracer::Color(0, 0, 0, 255, RayTracer::PLAIN);
    RayTracer::HitRecord closest;
    bool hitSomething = hitScene(*this, infiniteShapes, bvh, 1e-6, DBL_MAX, closest);

    if (!hitSomething) {
        const Math::Vector3D& dir = this->direction;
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

    if (closest.color.material == RayTracer::MIRROR) {
        Math::Vector3D n = closest.normal.normalize();
        const Math::Vector3D& d = this->direction;
        Math::Vector3D reflDir = this->reflect(d, n);
        RayTracer::Ray reflRay(closest.point + n * 1e-4, reflDir);
        RayTracer::Color reflected = reflRay.traceRay(infiniteShapes, bvh, lights, depth - 1);
        return reflected;
    }
    return this->computeLights(closest, infiniteShapes, bvh, lights);
}
