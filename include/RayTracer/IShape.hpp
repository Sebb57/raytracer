/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** IShape.hpp
*/

#pragma once
#ifndef ISHAPE_HPP_
    #define ISHAPE_HPP_

#include "RayTracer/AABB.hpp"
#include "RayTracer/Ray.hpp"
#include "Math.hpp"
#include <optional>


namespace RayTracer {

class Ray;
struct HitRecord;

class IShape {
    public:
        virtual ~IShape() = default;
        virtual bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const = 0;
        virtual std::optional<AABB> boundingBox() const = 0;
        virtual std::size_t transformCount() const = 0;
        virtual void translate(const Math::Vector3D& vec) = 0;
        virtual void rotate(const Math::Vector3D& rotation) = 0;
        virtual void scale(const Math::Vector3D& scaler) = 0;
    };

}

#endif /* ISHAPE_HPP_ */
