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

    public:
        Torus() = default;
        Torus(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, Math::Vector3D scale) : AShape(origin, color, direction.length() < 1e-6 ? Math::Vector3D(0.0, 1.0, 0.0) : direction, scale){};
        ~Torus() = default;

        bool hits(const Ray& ray, HitRecord& rec) const override;
};

}

#endif /* TORUS_HPP_ */
