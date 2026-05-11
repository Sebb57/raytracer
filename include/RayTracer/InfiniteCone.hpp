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

namespace RayTracer {

class InfiniteCone : public AShape {

    public:
        InfiniteCone() = default;
        InfiniteCone(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, Math::Vector3D scale): AShape(origin, color, direction.length() < 1e-6 ? Math::Vector3D(0.0, -1.0, 0.0) : direction, scale) {};
        ~InfiniteCone() = default;

        bool hits(const Ray& ray, HitRecord& rec) const override;
};

}

#endif /* INFINITE_CONE_HPP_ */
