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

bool refract(const Math::Vector3D& d, const Math::Vector3D& n, double ior, Math::Vector3D& refrDir)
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

        RayTracer::Color skyBottom(82, 205, 217, 255, Material(PLAIN));
        RayTracer::Color skyTop(255, 255, 255, 255, Material(PLAIN));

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
        Math::Vector3D n = closest.normal.normalize();
        Math::Vector3D d = this->direction.normalize();
        float cosi = std::clamp(d.dot(n), -1.0, 1.0);
        float ior = closest.color.material.ior;
        bool entering = cosi < 0.0;
        Math::Vector3D bias = n * 1e-4 * (entering ? 1.0 : -1.0);

        Math::Vector3D reflDir = this->reflect(d, n);
        Ray reflRay(closest.point + bias, reflDir);
        Color reflection = reflRay.traceRay(scene, lights, depth - 1);

        Math::Vector3D refrDir;
        Color refraction(0, 0, 0, 255, Material(PLAIN));
        if (refract(d, n, ior, refrDir)) {
            Ray refrRay(closest.point - bias, refrDir);
            refraction = refrRay.traceRay(scene, lights, depth - 1);
        } else {
            return reflection;
        }

        float R0 = ((1.0 - ior) / (1.0 + ior)) * ((1.0 - ior) / (1.0 + ior));
        float fresnel = R0 + (1.0 - R0) * pow(1.0 - std::fabs(cosi), 5.0);
        Color direct = computeLights(closest, scene, lights);
        return Color(
            direct.r * 0.2 + reflection.r * fresnel + refraction.r * (1.0 - fresnel),
            direct.g * 0.2 + reflection.g * fresnel + refraction.g * (1.0 - fresnel),
            direct.b * 0.2 + reflection.b * fresnel + refraction.b * (1.0 - fresnel),
            255);
    }
    return this->computeLights(closest, scene, lights);
}
