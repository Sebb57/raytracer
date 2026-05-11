/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Cone.hpp
*/

#pragma once
#ifndef CONE_HPP_
    #define CONE_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/AShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <optional>

namespace RayTracer {

class Cone : public AShape {
    double _radius = 0;
    double _height = 0;

    public:
        Cone() = default;
        Cone(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, Math::Vector3D scale) : AShape(origin, color, direction.length() < 1e-6 ? Math::Vector3D(0.0, -1.0, 0.0) : direction, scale) {};
        ~Cone() = default;

        bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
        std::optional<AABB> boundingBox() const override;
};

}

#endif /* CONE_HPP_ */
