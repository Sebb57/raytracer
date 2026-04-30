/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Sphere.cpp
*/

#include "RayTracer/Sphere.hpp"
#include "Utils.hpp"
#include <cmath>

RayTracer::Sphere::Sphere(Math::Point3D origin, const RayTracer::Color& color, double radius) : AShape(origin, color), _scale(Math::Vector3D(radius, radius, radius))
{}
RayTracer::Sphere::Sphere(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D scale) : AShape(origin, color), _scale(scale)
{}
bool RayTracer::Sphere::hits(const Ray& ray, HitRecord& rec) const
{
    Math::Vector3D oc = ray.origin - _origin;

    Math::Vector3D o = {
        oc.x / _scale.x,
        oc.y / _scale.y,
        oc.z / _scale.z
    };

    Math::Vector3D d = {
        ray.direction.x / _scale.x,
        ray.direction.y / _scale.y,
        ray.direction.z / _scale.z
    };

    double a = d.dot(d);
    double b = 2.0 * o.dot(d);
    double c = o.dot(o) - 1.0;

    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0)
        return false;

    double sqrtD = std::sqrt(discriminant);

    double t = (-b - sqrtD) / (2.0 * a);
    if (t < 0)
        t = (-b + sqrtD) / (2.0 * a);
    if (t < 0)
        return false;

    Math::Vector3D hitLocal = o + d * t;

    rec.t = t;

    rec.point = {
        _origin.x + hitLocal.x * _scale.x,
        _origin.y + hitLocal.y * _scale.y,
        _origin.z + hitLocal.z * _scale.z
    };

    Math::Vector3D normal = {
        hitLocal.x / _scale.x,
        hitLocal.y / _scale.y,
        hitLocal.z / _scale.z
    };

    rec.normal = normal.normalize();
    rec.color = _color;

    return true;
}