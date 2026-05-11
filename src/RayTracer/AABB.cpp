/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AABB
*/

#include "RayTracer/AABB.hpp"
#include "RayTracer/Ray.hpp"
#include <cmath>

bool RayTracer::AABB::hits(const Ray& ray, double tMin, double tMax) const
{
    const auto hitAxis = [&tMin, &tMax](double origin, double direction, double minValue, double maxValue) {
        if (std::abs(direction) < 1e-12)
            return origin >= minValue && origin <= maxValue;

        const double invDirection = 1 / direction;
        double t0 = (minValue - origin) * invDirection;
        double t1 = (maxValue - origin) * invDirection;

        if (invDirection < 0)
            std::swap(t0, t1);
        tMin = std::max(tMin, t0);
        tMax = std::min(tMax, t1);
        return tMax > tMin;
    };

    if (!hitAxis(ray.origin.x, ray.direction.x, this->min.x, this->max.x))
        return false;
    if (!hitAxis(ray.origin.y, ray.direction.y, this->min.y, this->max.y))
        return false;
    if (!hitAxis(ray.origin.z, ray.direction.z, this->min.z, this->max.z))
        return false;

    return true;
}

Math::Point3D RayTracer::AABB::center() const
{
    return Math::Point3D(
        (this->min.x + this->max.x) / 2,
        (this->min.y + this->max.y) / 2,
        (this->min.z + this->max.z) / 2
    );
}

RayTracer::AABB RayTracer::AABB::surroundingBox(const AABB& left, const AABB& right)
{
    return AABB(
        Math::Point3D(
            std::min(left.min.x, right.min.x),
            std::min(left.min.y, right.min.y),
            std::min(left.min.z, right.min.z)
        ),
        Math::Point3D(
            std::max(left.max.x, right.max.x),
            std::max(left.max.y, right.max.y),
            std::max(left.max.z, right.max.z)
        )
    );
}
