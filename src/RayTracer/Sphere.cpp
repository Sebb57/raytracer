/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Sphere.cpp
*/

#include "RayTracer/Sphere.hpp"
#include "Utils.hpp"
#include <cmath>

RayTracer::Sphere::Sphere(Math::Point3D origin, const RayTracer::Color& color, double radius) : AShape(origin, color), _radius(radius)
{}

bool RayTracer::Sphere::hits(const Ray& ray, HitRecord& rec) const
{
    Math::Vector3D oc = ray.origin - this->_origin;
    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - _radius * _radius;
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    double sqrtDiscriminant = std::sqrt(discriminant);
    double t = (-b - sqrtDiscriminant) / (2 * a);

    if (t < 0)
        t = (-b + sqrtDiscriminant) / (2 * a);
    if (t < 0)
        return false;
    rec.t = t;
    rec.point = ray.at(t);
    rec.normal = (rec.point - this->_origin).normalize();
    rec.color = this->_color;
    return true;
}
