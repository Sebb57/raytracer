/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** InfiniteCone.hpp
*/

#pragma once
#ifndef INFINITE_CONE_HPP_
    #define INFINITE_CONE_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/AShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <optional>

namespace RayTracer {

class InfiniteCone : public AShape {
    double _radius = 0;
    double _height = 0;

    public:
        InfiniteCone() = default;
        InfiniteCone(Math::Point3D origin, const RayTracer::Color& color, double radius, double height);
        ~InfiniteCone() = default;

        bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
        std::optional<AABB> boundingBox() const override;
};

}

#endif /* INFINITE_CONE_HPP_ */
