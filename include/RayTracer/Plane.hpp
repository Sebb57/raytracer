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
#include <optional>

namespace RayTracer {

class Plane : public AShape {
    private:
        static Math::Vector3D makeTangent(const Math::Vector3D& normal, const Math::Vector3D& dir);

    public:
        Math::Vector3D _normal;

        Plane(const Math::Point3D p, Math::Vector3D n, const Color& color, Math::Vector3D direction);

        bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
        std::optional<AABB> boundingBox() const override;
};

}

#endif /* PLANE_HPP_ */
