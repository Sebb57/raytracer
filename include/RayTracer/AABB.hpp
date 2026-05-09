/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AABB
*/

#pragma once
#ifndef AABB_HPP_
    #define AABB_HPP_

#include "Math/Point3D.hpp"
#include <algorithm>

namespace RayTracer {

class Ray;

class AABB {
    public:
        Math::Point3D min;
        Math::Point3D max;

        AABB() = default;
        AABB(const Math::Point3D& minPoint, const Math::Point3D& maxPoint) : min(minPoint), max(maxPoint) {}

        bool hits(const Ray& ray, double tMin, double tMax) const;
        Math::Point3D center() const;

        static AABB surroundingBox(const AABB& left, const AABB& right);
};

}

#endif /* AABB_HPP_ */
