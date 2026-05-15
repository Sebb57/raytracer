/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** InfiniteCylinder
*/
#include "RayTracer/InfiniteCylinder.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "constants.hpp"
#include <algorithm>
#include <cmath>
#include <optional>

bool RayTracer::InfiniteCylinder::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    const double radius = this->_scale.x;

    if (radius <= 0.0)
        return false;

    Math::Vector3D ca = this->_direction.normalize();
    if (ca.length() < 1e-8)
        ca = Math::Vector3D(0.0, 1.0, 0.0);

    Math::Vector3D d = ray.direction;
    Math::Vector3D oc = ray.origin - this->_origin;

    Math::Vector3D d_perp = d - ca * d.dot(ca);
    Math::Vector3D oc_perp = oc - ca * oc.dot(ca);

    double a = d_perp.dot(d_perp);
    if (std::abs(a) < 1e-8)
        return false;

    double b = 2.0 * oc_perp.dot(d_perp);
    double c = oc_perp.dot(oc_perp) - radius * radius;

    double discr = b * b - 4.0 * a * c;
    if (discr < 0.0)
        return false;

    double s = std::sqrt(discr);
    double t0 = (-b - s) / (2.0 * a);
    double t1 = (-b + s) / (2.0 * a);

    double t = t0;
    if (t <= tMin || t >= tMax) {
        t = t1;
        if (t <= tMin || t >= tMax)
            return false;
    }

    Math::Point3D p = ray.origin + d * t;

    rec.t = t;
    rec.point = p;

    Math::Vector3D hitVec = p - this->_origin;
    Math::Vector3D n = hitVec - ca * hitVec.dot(ca);
    rec.normal = n.normalize();

    rec.color = this->_color;

    rec.u = atan2(rec.normal.z, rec.normal.x) / (2 * M_PI) + 0.5;
    rec.v = hitVec.dot(ca);

    return true;
}

std::optional<RayTracer::AABB> RayTracer::InfiniteCylinder::boundingBox() const
{
    return std::nullopt;
}

extern "C" {
    std::size_t type()
    {
        return TYPE_SHAPE;
    }

    RayTracer::IShape *create(const RayTracer::ShapeParameters& parameters)
    {
        return new RayTracer::InfiniteCylinder(
            parameters.origin,
            parameters.color,
            parameters.direction,
            parameters.scale
        );
    }
}
