/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Sphere.hpp
*/

#pragma once
#ifndef SPHERE_HPP_
    #define SPHERE_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/AShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <optional>

namespace RayTracer {

class Sphere : public AShape {
    Math::Vector3D _scale;

    public:
        Sphere() = default;
        Sphere(Math::Point3D origin, const RayTracer::Color& color, double radius);
        Sphere(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D scale, Math::Vector3D direction);
        ~Sphere() = default;

        bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
        std::optional<AABB> boundingBox() const override;
};

}

#endif /* SPHERE_HPP_ */
