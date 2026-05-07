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
#include <algorithm>
#include <cfloat>
#include <cmath>

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}

RayTracer::Color RayTracer::Ray::computeLights(const RayTracer::HitRecord &hit, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights)
{
    RayTracer::Color color;

    for (const auto &light : lights)
        color += light->compute(hit, scene);
    return color;
}

bool RayTracer::Ray::refract(const Math::Vector3D& d, const Math::Vector3D& n, double ior, Math::Vector3D& refrDir)
{
    double dDotN = d.dot(n);
    double airIor = 1.0; //air ior, replace by constant
    double glassIor = ior;
    Math::Vector3D normal = n;

    if (dDotN > 0.0) {
        airIor = ior;
        glassIor = 1.0;
        normal.x = -n.x;
        normal.y = -n.y;
        normal.z = -n.z;
    } else {
        dDotN = -dDotN;
    }

    double eta = airIor / glassIor;
    double k = 1.0 - eta * eta * (1.0 - dDotN * dDotN);
    if (k < 0.0)
        return false;
    double factor = eta * dDotN - std::sqrt(k);
    refrDir.x = eta * d.x + factor * normal.x;
    refrDir.y = eta * d.y + factor * normal.y;
    refrDir.z = eta * d.z + factor * normal.z;
    return true;
}

RayTracer::Color RayTracer::Ray::computeSky()
{
    Math::Vector3D dir = this->direction.normalize();
    double t = 0.5 * (dir.y + 1.0);

    RayTracer::Color skyBottom(82, 205, 217, 255, Material(PLAIN));
    RayTracer::Color skyTop(255, 255, 255, 255, Material(PLAIN));

    RayTracer::Color result;
    result.r = ((1 - t) * skyBottom.r + t * skyTop.r);
    result.g = ((1 - t) * skyBottom.g + t * skyTop.g);
    result.b = ((1 - t) * skyBottom.b + t * skyTop.b);
    result.a = 255;
    return result;
}

RayTracer::Color RayTracer::Ray::computeMirror(RayTracer::HitRecord closest, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    Math::Vector3D n = closest.normal.normalize();
    Math::Vector3D d = this->direction.normalize();
    Math::Vector3D reflDir = this->reflect(d, n);
    RayTracer::Ray reflRay(closest.point + n * 1e-4, reflDir);
    RayTracer::Color reflected = reflRay.traceRay(scene, lights, depth - 1);
    return reflected;
}

RayTracer::Color RayTracer::Ray::computeGlass(RayTracer::HitRecord closest, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    Math::Vector3D n = closest.normal.normalize();
    Math::Vector3D d = this->direction.normalize();
    bool outside = d.dot(n) < 0.0;
    Math::Vector3D bias = n * 1e-4;

    Math::Vector3D reflDir = reflect(d, n).normalize();
    Ray reflRay(outside ? closest.point + bias : closest.point - bias, reflDir);
    Color reflection = reflRay.traceRay(scene, lights, depth - 1);

    Math::Vector3D refrDir;
    Color refraction(0, 0, 0, 255, Material(PLAIN));
    if (this->refract(d, n, closest.color.material.ior, refrDir)) {
        Ray refrRay(outside ? closest.point - bias : closest.point + bias, refrDir);
        refraction = refrRay.traceRay(scene, lights, depth - 1);
    }

    float cosi = std::fabs(d.dot(n));
    float ior = closest.color.material.ior;
    float R0 = (1.0f - ior) / (1.0f + ior);
    R0 *= R0;
    float fresnel = R0 + (1.0f - R0) * std::pow(1.0f - cosi, 5.0f);
    return Color(
        reflection.r * fresnel + refraction.r * (1.0 - fresnel),
        reflection.g * fresnel + refraction.g * (1.0 - fresnel),
        reflection.b * fresnel + refraction.b * (1.0 - fresnel),
        255);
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

    if (!hitSomething)
        return this->computeSky();

    if (closest.color.material.type == RayTracer::MIRROR)
        return this->computeMirror(closest, scene, lights, depth);
    if (closest.color.material.type == RayTracer::GLASS)
        return this->computeGlass(closest, scene, lights, depth);
    return this->computeLights(closest, scene, lights);
}
