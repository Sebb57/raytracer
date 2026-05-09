/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** InfiniteCone.cpp
*/

#include "constants.hpp"
#include "RayTracer/InfiniteCone.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

RayTracer::InfiniteCone::InfiniteCone(Math::Point3D origin, const RayTracer::Color& color, double radius, double height) : AShape(origin, color, Math::Vector3D(1,0,0)), _radius(radius), _height(height)
{}

bool RayTracer::InfiniteCone::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    const double epsilon = 1e-6;

    if (this->_height <= 0.0 || this->_radius <= 0.0)
        return false;

    Math::Vector3D oc = ray.origin - this->_origin;
    double angleValue = this->_radius / this->_height;
    angleValue *= angleValue;
    const double a = ray.direction.x * ray.direction.x + ray.direction.z *ray.direction.z - ray.direction.y * ray.direction.y * angleValue;
    const double b = 2 * (oc.x * ray.direction.x + oc.z * ray.direction.z - oc.y * ray.direction.y * angleValue);
    const double c = oc.x * oc.x + oc.z * oc.z - oc.y * oc.y * angleValue;
    const double discriminant = b * b - 4 * a * c;

    bool hit = false;
    double closestT = tMax;
    HitRecord tempRec;

    if (discriminant >= 0 && std::abs(a) > epsilon) {
        const double sqrtDiscriminant = std::sqrt(discriminant);
        const double t0 = (-b - sqrtDiscriminant) / (2*a);
        const double t1 = (-b + sqrtDiscriminant) / (2*a);

        for (double t : {t0, t1}) {
            if (t <= std::max(tMin, epsilon) || t >= closestT)
                continue;

            Math::Point3D point = ray.at(t);
            Math::Vector3D localPoint = point - this->_origin;
            Math::Vector3D normal(localPoint.x, -angleValue * localPoint.y, localPoint.z);

            closestT = t;
            hit = true;
            tempRec.t = t;
            tempRec.point = point;
            tempRec.normal = normal.normalize();
            if (tempRec.normal.dot(ray.direction) > 0.0)
                tempRec.normal *= -1;
            tempRec.color = this->_color;
        }
    }

    if (hit)
        rec = tempRec;
    return hit;
}

std::optional<RayTracer::AABB> RayTracer::InfiniteCone::boundingBox() const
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
        return new RayTracer::InfiniteCone(
            parameters.origin,
            parameters.color,
            parameters.radius,
            parameters.height
        );
    }
}
