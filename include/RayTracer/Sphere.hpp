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
#include "RayTracer/AShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"

namespace RayTracer {

class Sphere : public AShape {
    double _radius;

    public:
        Sphere() = default;
        Sphere(Math::Point3D origin, const RayTracer::Color& color, double radius);
        ~Sphere() = default;

        bool hits(const Ray& ray, HitRecord& rec) const override;
};

}

#endif /* SPHERE_HPP_ */
