/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Plane.hpp
*/

#pragma once
#ifndef PLANE_HPP_
    #define PLANE_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/AShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <cmath>

namespace RayTracer {

class Plane : public AShape {
    public:
        Math::Point3D _point;
        Math::Vector3D _normal;
        Color _color;

        Plane(Math::Point3D p, Math::Vector3D n, const Color& color) : _point(p), _normal(n.normalize()), _color(color) {}

        bool hits(const Ray& ray, HitRecord& rec) const override
        {
            double denom = _normal.dot(ray.direction);

            if (std::abs(denom) < 1e-6)
                return false;
            Math::Vector3D p0l0 = _point - ray.origin;
            double t = p0l0.dot(_normal) / denom;

            if (t < 0)
                return false;
            rec.t = t;
            rec.point = ray.at(t);
            rec.normal = _normal;
            rec.color = _color;
            return true;
        }
};

}

#endif /* PLANE_HPP_ */
