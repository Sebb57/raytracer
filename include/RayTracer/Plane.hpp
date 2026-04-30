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
    private:
        static Math::Vector3D makeTangent(const Math::Vector3D& normal, const Math::Vector3D& dir)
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

    public:
        Math::Vector3D _normal;

        Plane(const Math::Point3D p, Math::Vector3D n, const Color& color, Math::Vector3D direction)
            : AShape(p, color, makeTangent(n.normalize(), direction)), _normal(n.normalize()) {}

        bool hits(const Ray& ray, HitRecord& rec) const override
        {
            double denom = _normal.dot(ray.direction);

            if (std::abs(denom) < 1e-6)
                return false;
            Math::Vector3D p0l0 = _origin - ray.origin;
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
