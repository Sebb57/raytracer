/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.hpp
*/

#pragma once
#ifndef RAY_HPP_
    #define RAY_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"

namespace RayTracer {

struct HitRecord {
    Math::Point3D point;
    Math::Vector3D normal;
    Color color;
    double t;
};

class Ray {
    public:
        Math::Point3D origin;
        Math::Vector3D direction;

        Ray() = default;
        Ray(Math::Point3D origin, Math::Vector3D direction);
        ~Ray() = default;

        Math::Point3D at(double t) const { return this->origin + (this->direction * t); }
};

}

#endif /* RAY_HPP_ */
