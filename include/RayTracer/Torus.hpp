/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Torus.hpp
*/

#ifndef TORUS_HPP_
    #define TORUS_HPP_

#include "AShape.hpp"
#include "Color.hpp"

namespace RayTracer {

class Torus : public AShape {
    double _radius = 0; // R
    double _width = 0; // r

    public:
        Torus() = default;
        Torus(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, double radius, double width);
        ~Torus() = default;

        bool hits(const Ray& ray, HitRecord& rec) const override;
};

}

#endif /* TORUS_HPP_ */
