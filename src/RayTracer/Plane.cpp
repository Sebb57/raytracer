/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Plane.cpp
*/

#include "RayTracer/Plane.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "constants.hpp"

Math::Vector3D RayTracer::Plane::makeTangent(const Math::Vector3D& normal, const Math::Vector3D& dir)
{
    Math::Vector3D projected = dir - normal * dir.dot(normal);

    if (projected.length() < 1e-9) {
        Math::Vector3D fallback = (std::abs(normal.x) > 0.9)
            ? Math::Vector3D(0, 1, 0)
            : Math::Vector3D(1, 0, 0);
        projected = fallback - normal * fallback.dot(normal);
    }
    projected = projected.normalize();
    if (projected.length() < 1e-9)
        return Math::Vector3D(1, 0, 0);
    return projected;
}

RayTracer::Plane::Plane(const Math::Point3D p, Math::Vector3D n, const Color& color, Math::Vector3D direction)
    : AShape(p, color, makeTangent(n.normalize(), direction), Math::Vector3D(1, 1, 1)), _normal(n.normalize())
{}

bool RayTracer::Plane::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    double denom = this->_normal.dot(ray.direction);

    if (std::abs(denom) < 1e-6)
        return false;
    Math::Vector3D p0l0 = this->_origin - ray.origin;
    double t = p0l0.dot(this->_normal) / denom;

    if (t < tMin || t > tMax)
        return false;
    rec.t = t;
    rec.point = ray.at(t);
    Math::Vector3D e1;
    if (std::abs(this->_normal.x) > 0.9)
        e1 = Math::Vector3D::cross(this->_normal, Math::Vector3D(0,1,0));
    else
        e1 = Math::Vector3D::cross(this->_normal, Math::Vector3D(1,0,0));
    e1 = e1.normalize();
    Math::Vector3D e2 = Math::Vector3D::cross(this->_normal, e1).normalize();
    Math::Vector3D local = rec.point - this->_origin;
    rec.u = local.dot(e1);
    rec.v = local.dot(e2);
    rec.normal = this->_normal;
    rec.color = this->_color;
    return true;
}

std::optional<RayTracer::AABB> RayTracer::Plane::boundingBox() const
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
        return new RayTracer::Plane(
            parameters.origin,
            parameters.normal,
            parameters.color,
            parameters.direction
        );
    }
}
